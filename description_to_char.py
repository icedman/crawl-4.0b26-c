import re


def convert_description_appends(code: str) -> str:
    # Match patterns like:
    # description += "..." or multi-line strings ending with ";

    pattern = re.compile(
        r"""
        text\s*\+=\s*              # match 'description +=' with optional spaces
        (                                 # start capture group for full string
            (?:                           # non-capturing group for one or more strings
                "(?:[^"\\]|\\.)*"         # a quoted string, handling escaped quotes
                \s*                       # allow whitespace (including newlines) between strings
            )+
        )
        ;                                 # end with a semicolon
    """,
        re.VERBOSE,
    )

    def replacer(match):
        full_string = match.group(1)
        return f"APPEND_DESCRIPTION({full_string});"

    return pattern.sub(replacer, code)


# Example usage
if __name__ == "__main__":
    input_path = "./source/chardump.cc"
    output_path = "./source/chardump.c"

    with open(input_path, "r", encoding="utf-8") as f:
        original_code = f.read()

    modified_code = convert_description_appends(original_code)

    with open(output_path, "w", encoding="utf-8") as f:
        f.write(modified_code)

    print(f"Modified code written to {output_path}")
