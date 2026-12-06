import glob
import os
import shutil
import subprocess
import tempfile

Import("env")  # type: ignore # noqa F821


def generate_coverage(source, target, env):
    project_dir = env.subst("$PROJECT_DIR")
    build_dir = env.subst("$BUILD_DIR")
    cov_dir = os.path.join(project_dir, "coverage")
    json_dir = os.path.join(cov_dir, "json")

    shutil.rmtree(cov_dir, ignore_errors=True)
    os.makedirs(json_dir, exist_ok=True)

    test_suites = sorted(
        os.path.basename(p)
        for p in glob.glob(os.path.join(project_dir, "test", "*"))
        if os.path.isdir(p)
    )

    if not test_suites:
        print("No test suites found in test/")
        env.Exit(1)

    for suite in test_suites:
        print(f"\n=== Running suite: {suite} ===")
        shutil.rmtree(build_dir, ignore_errors=True)

        res = subprocess.run(["pio", "test", "-e", "native", "-f", suite])
        if res.returncode != 0:
            env.Exit(res.returncode)

        json_out = os.path.join(json_dir, f"{suite}.json")
        with tempfile.TemporaryDirectory() as gcovod:
            subprocess.run(
                [
                    "gcovr",
                    "-r",
                    project_dir,
                    build_dir,
                    "--filter",
                    ".*src.*",
                    "--filter",
                    ".*lib.*",
                    "--exclude",
                    ".*\\.pio.*",
                    "--json",
                    json_out,
                    "--gcov-object-directory",
                    gcovod,
                ],
                check=True,
            )

    print("\n=== Merging coverage reports ===")
    res = subprocess.run(
        [
            "gcovr",
            "-r",
            project_dir,
            "--add-tracefile",
            os.path.join(json_dir, "*.json"),
            "--html-nested",
            os.path.join(cov_dir, "index.html"),
            "--print-summary",
        ]
    )
    if res.returncode != 0:
        env.Exit(res.returncode)

    print(f"\nDone! Report saved to: {os.path.join(cov_dir, 'index.html')}")


env.AddCustomTarget(  # type: ignore # noqa F821
    name="coverage",
    dependencies=None,
    actions=[generate_coverage],
    title="Coverage Report",
    description="Run all native Unity test suites and generate an HTML coverage report",
)
env.AlwaysBuild("coverage")  # type: ignore # noqa F821
