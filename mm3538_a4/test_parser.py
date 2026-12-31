import re, subprocess, sys, os


def print_green(s): print("\033[92m{}\033[00m".format(s))
def print_yellow(s): print("\033[93m{}\033[00m".format(s))
def print_red(s): print("\033[91m{}\033[00m".format(s))


if __name__ == "__main__":
    assert len(sys.argv) == 2, "Usage: python test_parser.py <test_file.txt>"
    test_file_path = sys.argv[-1]
    test_file_name = os.path.basename(test_file_path).removesuffix('.txt')

    try:
        c_result = subprocess.run(['make', '-C', '.'], timeout=20, check=True, capture_output=True, text=True)
        print_green(f"Compiled program correctly with the output:")
        print(c_result.stdout)
    except Exception as e:
        print_red(f"Failed to compile the program with the exception:")
        print(e)
        exit(1)

    with open(test_file_path, "r") as f:
        content = f.read()
    sections = re.split(r'(?=CMDS:)', content)[1:]
    print_green(f"Found {len(sections)} tests in the test file")
    print_yellow(f"If this is incorrect check that 'CMDS:' is at the start of each test.")
    num_tests = 0

    for section in sections:
        lines = section.strip().split('\n')
        num_tests += 1
        print("=" * 40)
        print_green(f"Processing test {num_tests}...")

        assert len(lines) >= 3, "Each test must have at least CMDS, one instruction, and OUTS."
        assert lines[0].startswith("CMDS:"), "First line of each test must start with CMDS:"
        assert lines[-1].startswith("OUTS:"), "Last line of each test must start with OUTS:"

        cmd_args = lines[0].replace("CMDS:", "").split()
        for arg in cmd_args:
            split = arg.split('@')
            if len(split) != 2:
                print_red(f"Invalid command argument format (seperator must be @): {arg}")
                exit(1)

            reg, val = split
            if int(reg) < 0 or int(reg) > 31:
                print_red(f"Register number out of bounds (should be 0-31): \'{reg}\'")
                exit(1)
            if not val.startswith('0x'):
                print_red(f"Value must start with 0x to indicate hexadecimal format (e.g., 0xFF): \'{val}\'")
                exit(1)

            try:
                val_num = int(val, 16)
                if val_num < 0 or val_num > 0xFFFFFFFFFFFFFFFF:
                    print_red(f"Value must fit within a 64 bit register (0x0 to 0xFFFFFFFFFFFFFFFF): \'{val}\'")
                    exit(1)
            except ValueError:
                print_red(f"Value must be a valid hexadecimal number: \'{val}\'")
                exit(1)

        out_args = lines[-1].replace("OUTS:", "").split()
        for arg in out_args:
            split = arg.split('@')
            if len(split) != 2:
                print_red(f"Invalid output argument format (seperator must be @): {arg}")
                exit(1)

            reg, val = split
            if int(reg) < 0 or int(reg) > 31:
                print_red(f"Register number out of bounds (should be 0-31): \'{reg}\'")
                exit(1)
            if not val.startswith('0x'):
                print_red(f"Value must start with 0x to indicate hexadecimal format (e.g., 0xFF): \'{val}\'")
                exit(1)

            try:
                val_num = int(val, 16)
                if val_num < 0 or val_num > 0xFFFFFFFFFFFFFFFF:
                    print_red(f"Value must fit within a 64 bit register (0x0 to 0xFFFFFFFFFFFFFFFF): \'{val}\'")
                    exit(1)
            except ValueError:
                print_red(f"Value must be a valid hexadecimal number: \'{val}\'")
                exit(1)

        test_asm = [line.strip() for line in lines[1:-1]]
        os.makedirs(f'./{test_file_name}', exist_ok=True)
        with open(f"./{test_file_name}/test{num_tests:02d}.s", "w") as f:
            f.write("\n".join(test_asm))
        print_green(f"Writing {len(test_asm)} assembly instructions to ./{test_file_name}/test{num_tests:02d}.s")

        try:
            subprocess.run(['as', f"./{test_file_name}/test{num_tests:02d}.s", '-o', f'./{test_file_name}/tmp.o'], timeout=20, check=True, capture_output=True, text=True)
            print_green(f"Successfully assembled ./{test_file_name}/test{num_tests:02d}.s to ./{test_file_name}/tmp.o")
        except Exception as e:
            print_red(f"Failed to assemble ./{test_file_name}/test{num_tests:02d}.s with the exception:")
            print(e)
            exit(1)

        try:
            subprocess.run(['objcopy', f'./{test_file_name}/tmp.o', '-O', 'binary', f'./{test_file_name}/prog.bin'], timeout=20, check=True, capture_output=True, text=True)
            print_green(f"Successfully converted ./{test_file_name}/tmp.o to binary ./{test_file_name}/prog.bin")
        except Exception as e:
            print_red(f"Failed to convert ./{test_file_name}/tmp.o to machine code with the exception:")
            print(e)
            exit(1)

        test_result = subprocess.run(['qemu', './runner'] + cmd_args, stdin=open(f'./{test_file_name}/prog.bin', 'r'), timeout=20, capture_output=True, text=True)
        if test_result.returncode:
            print_red(f"Failed to run test {num_tests:02d} with return code {test_result.returncode}.")
            print(f"stdout: {test_result.stdout}")
            print(f"stderr: {test_result.stderr}")
            exit(1)
        else:
            nonzero_outputs = [line for line in test_result.stdout.strip().split('\n') if not line.endswith('0x0')]
            nonzero_outputs = "\n".join(nonzero_outputs)

            print(f"\nTest {num_tests:02d} nonzero outputs (from your program):\n{nonzero_outputs}\n")
            print_yellow(f"Check the output above against the expected outputs below (from your test file):")
            print(lines[-1])

    try:
        subprocess.run(['make', 'clean'], capture_output=True, timeout=10)
        subprocess.run(['rm', f'./{test_file_name}/prog.bin'], capture_output=True, timeout=10)
    except Exception as e:
        print_red(f"Failed to clean compilation files with the exception:")
        print(e)
