import os
import re
import json

def extract_functions_from_header(file_path):
    func_pattern = re.compile(r"^\s*[\w\s\*\&]+?\s+(\w+)\s*\((.*?)\)\s*;")
    param_pattern = re.compile(r"\b(\w+)\b(?:\s*/\*\s*=\s*(.*?)\s*\*/)?")

    functions = []

    with open(file_path, "r", encoding="utf-8", errors="ignore") as f:
        for line in f:
            line = line.strip()
            if (
                "(" in line
                and ")" in line
                and line.endswith(";")
                and not line.endswith(");")
            ):
                continue  # skip likely macros
            match = func_pattern.match(line)
            if match:
                func_name = match.group(1)
                params_raw = match.group(2)
                param_list = []
                for param in params_raw.split(","):
                    param = param.strip()
                    if not param:
                        continue
                    param_match = param_pattern.findall(param)
                    if param_match:
                        name, default = param_match[-1]
                        param_list.append((name, default.strip() if default else None))
                functions.append((func_name, param_list))
    return functions


def scan_directory_for_headers(directory):
    all_functions = []
    for root, _, files in os.walk(directory):
        for file in files:
            if file.endswith(".h"):
                file_path = os.path.join(root, file)
                funcs = extract_functions_from_header(file_path)
                all_functions.extend(funcs)
    return all_functions


# Example usage
if __name__ == "__main__":
    directory = "./source"  # Replace with your directory
    functions = scan_directory_for_headers(directory)
    filtered = {}
    for func_name, params in functions:
        # print("========================")
        # print(f"Function: {func_name}")
        hasDefault = False
        for name, default in params:
            # print(f"  Param: {name}, Default: {default}")
            if not default is None:
                filtered[func_name] = [params];
        # print("--")

    # print(filtered)
    print(json.dumps(filtered, indent=2))       