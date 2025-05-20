import re
import os

fn = "mpr"
vars = [0, 0]


def transform_mpr_calls(code):
    # Regex to match mpr("...") or mpr("...", ...) with optional whitespace
    pattern = re.compile(
        rf"""
        \b{re.escape(fn)}     # match the function name
        \s*                          # optional spaces
        \(                           # opening parenthesis
        (?P<args>                    # capture all arguments inside ()
            [^()]*?                  # match anything except parentheses (non-greedy)
        )
        \)                           # closing parenthesis
        \s*;                         # semicolon
        """,
        re.VERBOSE,
    )

    def replacer(match):
        args = match.group("args")
        parts = [p.strip() for p in args.split(",")]
        if len(parts) == 1:
            return f"{fn}({parts[0]}, {vars[0]}, {vars[1]});"
        elif len(parts) == 2:
            return f"{fn}({parts[0]}, {parts[1]}, {vars[1]});"
        else:
            return match.group(0)  # leave unchanged

    return pattern.sub(replacer, code)


def fix_function_call(path):
    print(path)

    # Example usage:
    with open(path, "r") as f:
        content = f.read()

    updated_content = transform_mpr_calls(content)

    if updated_content != content:
        print("updated..")
        with open(path, "w") as f:
            f.write(updated_content)


def process_directory(directory):
    for root, _, files in os.walk(directory):
        for file in files:
            if file.endswith(".c"):
                path = os.path.join(root, file)
                fix_function_call(path)
                print(path)


if __name__ == "__main__":
    process_directory("./source")  # scan current directory

# fix_function_call('./source/acr.c')

# cnt = "mpr(info, MSGCH_DURATION);"

# res = transform_mpr_calls(cnt)
# print(res)
