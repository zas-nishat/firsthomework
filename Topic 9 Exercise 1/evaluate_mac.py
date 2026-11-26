import signal
import subprocess
import sys
import zipfile
from pathlib import Path


# ============================================================
# CONFIGURATION
# ============================================================

PROGRAM_ARGS = [
    ["config_ok.txt", "getString", "name", "getInt", "width", "getInt", "height", "getDouble", "scale", "getBool", "verbose", "has", "name"],  # Valid file: all getters
    ["config_ok.txt", "getDouble", "width", "getString", "height"],  # Valid file: int read as double and as string
    ["config_ok.txt", "has", "depth", "getBoolOr", "debug", "true", "getBoolOr", "debug", "false"],  # Valid file: has() on a missing key, getBoolOr default for a missing key
    ["config_ok.txt", "getBoolOr", "verbose", "false"],  # Valid file: getBoolOr on an existing key uses the file's value
    ["config_ok.txt", "getString", "depth", "getInt", "depth", "getDouble", "depth", "getBool", "depth"],  # Valid file: MissingKeyError from every getter
    ["config_ok.txt", "getInt", "name", "getInt", "scale", "getBool", "width", "getDouble", "name"],  # Valid file: ValueError when the value has the wrong type
    ["config_nothere.txt"],  # Missing file
    ["config_no_equals.txt", "getString", "name"],  # Line without '='
    ["config_empty_key.txt", "getString", "name"],  # Empty key
    ["config_duplicate_key.txt", "getString", "name"],  # Duplicate key
    ["config_missing_key.txt", "getInt", "width", "getInt", "height", "getDouble", "scale"],  # Missing key: other keys still work
    ["config_bad_int.txt", "getString", "width", "getInt", "width", "getInt", "height"],  # Bad int: stored as a string, fails only when read as int
    ["config_int_too_big.txt", "getInt", "width", "getInt", "height"],  # Int too big
    ["config_bad_double.txt", "getDouble", "scale", "getString", "scale"],  # Bad double
    ["config_bad_bool.txt", "getBool", "verbose", "getBoolOr", "verbose", "true", "getString", "verbose"],  # Bad bool: getBool and getBoolOr both throw
    [],  # No arguments: the demo
]

EXPECTED_OUTPUTS = [
    # Valid file: all getters
    (
        "getString name -> demo\n"
        "getInt width -> 80\n"
        "getInt height -> 60\n"
        "getDouble scale -> 1.5\n"
        "getBool verbose -> true\n"
        "has name -> true\n"
    ),
    # Valid file: int read as double and as string
    (
        "getDouble width -> 80\n"
        "getString height -> 60\n"
    ),
    # Valid file: has() on a missing key, getBoolOr default for a missing key
    (
        "has depth -> false\n"
        "getBoolOr debug true -> true\n"
        "getBoolOr debug false -> false\n"
    ),
    # Valid file: getBoolOr on an existing key uses the file's value
    (
        "getBoolOr verbose false -> true\n"
    ),
    # Valid file: MissingKeyError from every getter
    (
        "getString depth -> [key] missing key 'depth'\n"
        "getInt depth -> [key] missing key 'depth'\n"
        "getDouble depth -> [key] missing key 'depth'\n"
        "getBool depth -> [key] missing key 'depth'\n"
    ),
    # Valid file: ValueError when the value has the wrong type
    (
        "getInt name -> [value] key 'name' has invalid value 'demo'\n"
        "getInt scale -> [value] key 'scale' has invalid value '1.5'\n"
        "getBool width -> [value] key 'width' has invalid value '80'\n"
        "getDouble name -> [value] key 'name' has invalid value 'demo'\n"
    ),
    # Missing file
    (
        "[file] cannot open file 'config_nothere.txt'\n"
    ),
    # Line without '='
    (
        "[format] line 3: missing '='\n"
    ),
    # Empty key
    (
        "[format] line 2: empty key\n"
    ),
    # Duplicate key
    (
        "[format] line 4: duplicate key 'width'\n"
    ),
    # Missing key: other keys still work
    (
        "getInt width -> 80\n"
        "getInt height -> [key] missing key 'height'\n"
        "getDouble scale -> 1.5\n"
    ),
    # Bad int: stored as a string, fails only when read as int
    (
        "getString width -> 80px\n"
        "getInt width -> [value] key 'width' has invalid value '80px'\n"
        "getInt height -> 60\n"
    ),
    # Int too big
    (
        "getInt width -> [value] key 'width' has invalid value '99999999999'\n"
        "getInt height -> 60\n"
    ),
    # Bad double
    (
        "getDouble scale -> [value] key 'scale' has invalid value 'fast'\n"
        "getString scale -> fast\n"
    ),
    # Bad bool: getBool and getBoolOr both throw
    (
        "getBool verbose -> [value] key 'verbose' has invalid value 'yes'\n"
        "getBoolOr verbose true -> [value] key 'verbose' has invalid value 'yes'\n"
        "getString verbose -> yes\n"
    ),
    # No arguments: the demo
    (
        "getString name -> demo\n"
        "getInt width -> 80\n"
        "getInt height -> 60\n"
        "getDouble scale -> 1.5\n"
        "getBoolOr verbose false -> true\n"
    ),
]

GREEN = "\033[92m"
RED   = "\033[91m"
RESET = "\033[0m"

IS_WINDOWS = sys.platform.startswith("win")

# Platform-specific build script and executable names.
COMPILE_SCRIPT = "compile.bat" if IS_WINDOWS else "compile.sh"
COMPILE_CMD    = ["cmd.exe", "/c", "compile.bat"] if IS_WINDOWS else ["bash", "compile.sh"]
EXE_NAME       = "homework.exe" if IS_WINDOWS else "homework"

# Seconds before a run is considered hung (e.g. infinite loop).
RUN_TIMEOUT = 10

# Common Windows crash codes (NTSTATUS), shown instead of a debugger report.
WINDOWS_CRASH_CODES = {
    0xC0000005: "access violation (invalid memory access, e.g. bad pointer / out-of-bounds)",
    0xC00000FD: "stack overflow (e.g. infinite recursion)",
    0xC0000094: "integer division by zero",
    0xC0000374: "heap corruption",
    0xC0000409: "stack buffer overrun / fast-fail",
    0xC000001D: "illegal instruction",
    0xC0000096: "privileged instruction",
}

def evaluate_output(outputs: list[str]) -> str:
    """
    Process all outputs produced by homework.exe.

    `outputs[0]` corresponds to PROGRAM_ARGS[0]
    `outputs[1]` corresponds to PROGRAM_ARGS[1]
    etc.

    Replace this with your own evaluation logic.
    """

    # Simple accuracy score + explanation
    n_tests = len(PROGRAM_ARGS)
    n_fails = 0
    str_fails = ""
    for i in range(n_tests):
        if outputs[i].strip() != EXPECTED_OUTPUTS[i].strip():
            n_fails += 1
            str_fails += f"{RED}\nargs {PROGRAM_ARGS[i]} should provide {EXPECTED_OUTPUTS[i]} but got {outputs[i]}{RESET}"

    return f"{n_tests - n_fails}/{n_tests}." + str_fails

# ============================================================
# HELPERS
# ============================================================

def run_command(command, cwd):
    """Run a command and return (success, output)."""

    try:
        result = subprocess.run(
            command,
            cwd=cwd,
            capture_output=True,
            text=True,
            shell=False,
        )

        output = (result.stdout + "\n" + result.stderr).strip()

        return result.returncode == 0, output

    except Exception as e:
        return False, str(e)


def compile_student(student_dir: Path):
    """Run the compile script and verify the executable was created."""

    compile_script = student_dir / COMPILE_SCRIPT

    if not compile_script.is_file():
        return False, f"missing {COMPILE_SCRIPT}"

    success, output = run_command(COMPILE_CMD, cwd=student_dir)

    if not success:
        return False, f"compilation failed: {output}"

    exe = student_dir / EXE_NAME

    if not exe.is_file():
        return False, f"{EXE_NAME} not produced"

    return True, None


def describe_crash(returncode: int) -> str:
    """Turn a process exit code into a human-readable explanation."""

    if IS_WINDOWS:
        code = returncode & 0xFFFFFFFF
        known = WINDOWS_CRASH_CODES.get(code)
        if known:
            return f"crashed with 0x{code:08X}: {known}"
        return f"exited with non-zero code {returncode} (0x{code:08X})"

    # POSIX: negative return code means "killed by signal N"
    if returncode < 0:
        try:
            name = signal.Signals(-returncode).name
        except ValueError:
            name = f"signal {-returncode}"
        hints = {
            "SIGSEGV": "segmentation fault (invalid memory access)",
            "SIGBUS": "bus error (invalid memory access)",
            "SIGFPE": "arithmetic error (e.g. division by zero)",
            "SIGABRT": "aborted (e.g. failed assert, double free, heap corruption)",
            "SIGILL": "illegal instruction",
        }
        return f"crashed with {name}" + (f": {hints[name]}" if name in hints else "")

    return f"exited with non-zero code {returncode}"


def run_homework(student_dir: Path):
    exe = student_dir / EXE_NAME

    if not exe.is_file():
        return False, [], f"missing {EXE_NAME}"

    outputs = []

    for args in PROGRAM_ARGS:
        try:
            result = subprocess.run(
                [str(exe), *args],
                cwd=student_dir,
                capture_output=True,
                text=True,
                timeout=RUN_TIMEOUT,
            )
        except subprocess.TimeoutExpired:
            return False, outputs, (
                f"program timed out after {RUN_TIMEOUT}s with arguments: {args} "
                f"(infinite loop?)"
            )

        if result.returncode == 0:
            outputs.append(result.stdout.strip())
            continue

        # Program failed/crashed: report what we know, no debugger needed.
        details = describe_crash(result.returncode)
        stderr = result.stderr.strip()
        stdout = result.stdout.strip()

        message = f"program failed with arguments: {args}\n{details}"
        if stderr:
            message += f"\nstderr:\n{stderr}"
        if stdout:
            message += f"\nstdout before failure:\n{stdout}"

        return False, outputs, message

    return True, outputs, None


def grade_one(student_name: str, student_dir: Path):
    """Compile, run, and evaluate a single student directory.

    Returns a (student_name, result_str) tuple, matching the shape
    used in the results list.
    """

    # ----------------------------------------------------
    # Compile
    # ----------------------------------------------------

    success, error = compile_student(student_dir)

    if not success:
        return (student_name, error)

    # ----------------------------------------------------
    # Run program multiple times
    # ----------------------------------------------------

    success, outputs, error = run_homework(student_dir)

    if not success:
        return (student_name, error)

    # ----------------------------------------------------
    # Evaluate all outputs
    # ----------------------------------------------------

    try:
        evaluation = evaluate_output(outputs)
        return (student_name, evaluation)

    except Exception as e:
        return (student_name, f"evaluation failed: {e}")


# ============================================================
# MAIN
# ============================================================

def main():

    base_dir = Path(__file__).resolve().parent

    run_here = "-here" in sys.argv[1:]

    results = []

    # --------------------------------------------------------
    # "-here" mode: skip zip handling, grade the current folder
    # directly (compile.bat + homework.exe already in place).
    # --------------------------------------------------------

    if run_here:

        print(f"Processing (in place): {base_dir.name}")

        results.append(grade_one(base_dir.name, base_dir))

        print()
        print("=" * 60)
        print("RESULTS")
        print("=" * 60)

        for student_name, result in results:
            print(f"{GREEN}{student_name}{RESET}: {result}")

        return

    # --------------------------------------------------------
    # Normal mode: unzip each submission and grade it
    # --------------------------------------------------------

    zip_files = sorted(base_dir.glob("*.zip"))

    if not zip_files:
        print("No .zip files found.")
        return

    for zip_path in zip_files:

        student_name = zip_path.stem.strip(" .")
        student_dir = base_dir / student_name

        print(f"Processing: {student_name}")

        # ----------------------------------------------------
        # 1. Extract ZIP
        # ----------------------------------------------------

        try:
            student_dir.mkdir(exist_ok=True)

            with zipfile.ZipFile(zip_path, "r") as zip_file:
                zip_file.extractall(student_dir)

        except zipfile.BadZipFile:
            results.append((student_name, "invalid zip"))
            continue

        except Exception as e:
            results.append((student_name, f"extraction failed: {e}"))
            continue

        # ----------------------------------------------------
        # 2-4. Compile, run, evaluate
        # ----------------------------------------------------

        results.append(grade_one(student_name, student_dir))

    # ========================================================
    # FINAL RESULTS
    # ========================================================

    print()
    print("=" * 60)
    print("RESULTS")
    print("=" * 60)

    for student_name, result in results:
        print(f"{GREEN}{student_name}{RESET}: {result}")


if __name__ == "__main__":
    main()