import sys
import os.path
import subprocess
import re

if len(sys.argv) < 2:
    print("Usage: python qemu_test_runner.py <build_dir>")
    sys.exit(1)

print("\n--- Starting Test Runner for QEMU ---")

build_dir = sys.argv[1]
merged_bin = os.path.join(build_dir, "merged_firmware.bin")
elf_file = os.path.join(build_dir, "firmware.elf")

qemu_path = os.path.expanduser("~/Apps/qemu/bin")
toolchain_path = os.path.expanduser(
    "~/.platformio/packages/toolchain-xtensa-esp-elf/bin/"
)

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

# Flush Python's output buffers before handing control to QEMU
sys.stdout.flush()

# Launch QEMU and capture stdout
process = subprocess.Popen(
    qemu_cmd,
    stdout=subprocess.PIPE,
    stderr=subprocess.STDOUT,
    text=True,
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
        if "Failures" in line and "Ignored" in line:
            # Read one more line to catch the final "OK" or "FAIL"
            final_line = process.stdout.readline()  # type: ignore
            sys.stdout.write(final_line)
            sys.stdout.flush()
            break  # Exit the loop to kill QEMU
        if "FAIL: Expected" in line:
            final_line = process.stdout.readline()  # type: ignore
            sys.stdout.write(final_line)
            sys.stdout.flush()
            break  # Exit the loop to kill QEMU

except KeyboardInterrupt:
    pass
finally:
    process.terminate()
    process.wait()
