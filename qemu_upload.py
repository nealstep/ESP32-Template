Import("env")  # type: ignore # noqa F821
from SCons.Script import COMMAND_LINE_TARGETS  # type: ignore[import,no-redef]  # noqa F811


def launch_qemu(source, target, env):
    import os.path
    import re
    import sys
    import subprocess

    build_dir = env.subst("$BUILD_DIR")
    merged_bin = f"{build_dir}/merged_firmware.bin"
    elf_file = os.path.join(build_dir, "firmware.elf")
    toolchain_path = os.path.expanduser(
        "~/.platformio/packages/toolchain-xtensa-esp-elf/bin/"
    )
    print("\n--- Merging Binaries for QEMU ---")
    merge_cmd = (
        "/usr/bin/esptool"
        " --chip esp32 merge_bin"
        " --flash_mode dio"
        " --flash_freq 40m"
        " --fill-flash-size 4MB"
        f' -o "{merged_bin}"'
        f' 0x1000 "{build_dir}/bootloader.bin"'
        f' 0x8000 "{build_dir}/partitions.bin"'
        f' 0x10000 "{build_dir}/firmware.bin"'
    )

    # Execute the merge command
    if env.Execute(merge_cmd) != 0:
        print("Failed to merge binaries.")
        return

    # Intercept the test sequence so we don't hang the pipeline
    if "test" in COMMAND_LINE_TARGETS:  # type: ignore # noqa F821
        print("\n--- Test Mode Detected: Skipping QEMU boot ---")
        return
    if "__test" in COMMAND_LINE_TARGETS:  # type: ignore # noqa F821
        print("\n--- Test Mode Detected: Skipping QEMU boot ---")
        return

    print("\n--- Booting QEMU (Press Ctrl+A, then X to exit) ---")
    qemu_path = os.path.expanduser("~/Apps/qemu/bin")
    qemu_cmd = [
        f"{qemu_path}/qemu-system-xtensa",
        "-nographic",
        "-no-reboot",
        "-machine",
        "esp32",
        "-icount",
        "shift=1,align=on,sleep=on",
        "-drive",
        f"file={merged_bin},if=mtd,format=raw",
    ]

    # Launch the emulator
    # env.Execute(qemu_cmd)

    # Flush Python's output buffers before handing control to QEMU
    sys.stdout.flush()

    # Launch QEMU and capture stdout
    process = subprocess.Popen(
        qemu_cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True
    )
    backtrace_regex = re.compile(r"(0x[0-9a-fA-F]+):0x")

    try:
        for line in process.stdout:  # type: ignore
            sys.stdout.write(line)
            sys.stdout.flush()

            if "Backtrace:" in line:
                pcs: list[str] = backtrace_regex.findall(line)
                if pcs:
                    print("\n\033[91m--- Exception Decoder ---\033[0m")
                    cmd = [
                        f"{toolchain_path}/xtensa-esp-elf-addr2line",
                        "-pfiaC",
                        "-e",
                        elf_file,
                    ]
                    cmd.extend(pcs)
                    subprocess.run(cmd)
                    print("\033[91m-------------------------\033[0m\n")

            # Unity outputs this summary at the very end of the test suite
            if line.strip() == "~~~~DONE~~~~":
                sys.stdout.flush()
                break  # Exit the loop to kill QEMU

    except KeyboardInterrupt:
        pass
    finally:
        process.terminate()
        process.wait()


# Replace the default upload behavior with our custom function
env.Replace(UPLOADCMD=launch_qemu)  # type: ignore # noqa F821
