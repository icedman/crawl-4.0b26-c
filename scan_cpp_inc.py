import os
import re


def find_cpp_includes(file_path):
    for encoding in ["utf-8", "latin1"]:
        try:
            with open(file_path, "r", encoding=encoding) as f:
                return find_cpp_includes_from_lines(f.readlines())
        except UnicodeDecodeError:
            continue
    print(f"Could not decode file: {file_path}")
    return []


def find_cpp_includes_from_lines(lines):
    cpp_includes = []
    include_pattern = re.compile(r"^\s*#include\s*<([^>]+)>")
    for i, line in enumerate(lines):
        match = include_pattern.match(line)
        if match:
            header = match.group(1)
            if not header.endswith(".h"):
                cpp_includes.append((i + 1, header.strip()))
    return cpp_includes


def process_directory(directory):
    for root, _, files in os.walk(directory):
        for file in files:
            if file.endswith(".h") or file.endswith(".cc"):
                path = os.path.join(root, file)
                cpp_includes = find_cpp_includes(path)
                if cpp_includes:
                    print(f"\n{path}:")
                    for line_num, header in cpp_includes:
                        print(f"  Line {line_num}: <{header}>")


if __name__ == "__main__":
    process_directory("./source")  # scan current directory
