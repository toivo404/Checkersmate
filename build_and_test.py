import subprocess
import sys
import shutil
from pathlib import Path


ROOT = Path(__file__).parent.resolve()
BIN_DIR = ROOT / "bin" / "Debug" / "x64"

# Adjust if VS is installed elsewhere
VCVARS = (
    r"C:\Program Files\Microsoft Visual Studio\2022\Community"
    r"\VC\Auxiliary\Build\vcvars64.bat"
)

TEST_EXECUTABLES = [
    BIN_DIR / "ttt_tests.exe",
    BIN_DIR / "ttt_mc_tests.exe",
    BIN_DIR / "poker_ai_battle.exe",
]


def run(cmd, cwd=None):
    print(f"> {cmd}")
    result = subprocess.run(cmd, cwd=cwd, shell=True)
    if result.returncode != 0:
        sys.exit(result.returncode)


def clean():
    if BIN_DIR.exists():
        shutil.rmtree(BIN_DIR)

    for obj in ROOT.glob("*.obj"):
        obj.unlink()


def build():
    # Important: vcvars64.bat AND build.bat must run in the same shell
    cmd = f'"{VCVARS}" && build.bat'
    run(cmd, cwd=ROOT)


def run_tests():
    for exe in TEST_EXECUTABLES:
        if not exe.exists():
            print(f"ERROR: Missing test executable: {exe}")
            sys.exit(1)

        print(f"Running {exe.name}")
        # Run poker AI battle with fewer games for quick testing
        if "poker_ai_battle" in exe.name:
            run(f"{str(exe)} 100")
        else:
            run(str(exe))


def main():
    print("=== CLEAN ===")
    clean()

    print("=== BUILD ===")
    build()

    print("=== TEST ===")
    run_tests()

    print("=== ALL OK ===")


if __name__ == "__main__":
    main()
