import re
import os


def extract_functions(c_code):
    functions = []
    pattern = re.compile(
        r"([a-zA-Z_][a-zA-Z0-9_*\s]+)\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*\(([^)]*)\)\s*{"
    )

    pos = 0
    while True:
        match = pattern.search(c_code, pos)
        if not match:
            break

        return_type, func_name, args = match.groups()
        start = match.end() - 1
        brace_count = 1
        end = start + 1
        while end < len(c_code) and brace_count > 0:
            if c_code[end] == "{":
                brace_count += 1
            elif c_code[end] == "}":
                brace_count -= 1
            end += 1

        body = c_code[start:end]
        functions.append((func_name, body))
        pos = end

    return functions


def is_recursive(func_name, body):
    call_pattern = re.compile(r"\b" + re.escape(func_name) + r"\s*\(")
    return bool(call_pattern.search(body))


def find_recursive_functions_in_file(file_path):
    with open(file_path, "r", errors="ignore") as f:
        code = f.read()

    funcs = extract_functions(code)
    for name, body in funcs:
        recursive = is_recursive(name, body)
        if recursive:
            print(
                f"{file_path} :: {name}: {'RECURSIVE' if recursive else 'not recursive'}"
            )


def scan_directory_for_c_files(directory):
    for root, dirs, files in os.walk(directory):
        for file in files:
            if file.endswith(".cc"):
                full_path = os.path.join(root, file)
                find_recursive_functions_in_file(full_path)


# Example usage
if __name__ == "__main__":
    import sys

    if len(sys.argv) != 2:
        print("Usage: python scan_recursive.py /path/to/c/code")
    else:
        scan_directory_for_c_files(sys.argv[1])
