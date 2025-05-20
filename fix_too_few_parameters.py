import json
import re

pattern = r"""
    (?P<filename>[\w./-]+):        # filename
    (?P<line>\d+):\d+:             # line number (column is ignored)
    .*?function\s+‘(?P<func>\w+)’  # function name inside fancy quotes
    .*?expected\s+(?P<expected>\d+),\s+have\s+(?P<given>\d+)  # expected and given args
"""


def is_numeric(s):
    try:
        float(s)
        return True
    except ValueError:
        return False


def extract_error(log):
    match = re.search(pattern, log, re.VERBOSE)
    if match:
        # print("Filename:", match.group("filename"))
        # print("Line number:", match.group("line"))
        # print("Function name:", match.group("func"))
        # print("Expected arguments:", match.group("expected"))
        return {
            "Filename": match.group("filename").replace("../source", "./source"),
            "LineNumber": match.group("line"),
            "FunctionName": match.group("func"),
            "ExpectedArguments": match.group("expected"),
            "GivenArguments": match.group("given"),
        }
    else:
        None


funcs = {}
with open("./functions.json") as f:
    s = f.read()
    funcs = json.loads(s)

files = {}


def fix_error(error, default_args):
    # print(error)
    # print(default_args)

    fileName = error["Filename"]

    lines = []
    if fileName in files:
        lines = files[fileName]
    else:
        for l in open(fileName):
            lines.append(l)
        files[fileName] = lines

    ln = int(error["LineNumber"])
    if ln < len(lines):
        line = lines[ln - 1]

        print("<><><><><><>")
        print(line)
        print(error)
        print(default_args)

        # Get function details
        func_name = error["FunctionName"]
        expected = int(error["ExpectedArguments"])
        given = int(error["GivenArguments"])

        # Flatten default args (in case it's 2D)
        flat_defaults = default_args[0]

        # Regex to find the function call and its args
        pattern = rf"({func_name}\s*\((.*?)\))"
        match = re.search(pattern, line)

        if match:
            full_call = match.group(1)  # e.g., mons_near(mon)
            args_str = match.group(2)  # e.g., mon
            args = [arg.strip() for arg in args_str.split(",") if arg.strip()]

            # re-combine two strings split by ,
            if (len(args) > 1):
                if args[0].startswith('"') and not args[0].endswith('"'):
                    if args[1].endswith('"') and not args[1].startswith('"'):
                        a = args[0] + ', ' + args[1]
                        args = args[2:]
                        args.insert(0, a)

            # Fill in missing arguments
            while len(args) < expected:
                i = len(args)
                default_val = flat_defaults[i][1]
                args.append(str(default_val) if default_val is not None else "NULL")

            # Reconstruct function call
            new_call = f"{func_name}({', '.join(args)})"
            fixed_line = line.replace(full_call, new_call)

            lines[ln - 1] = fixed_line

            print("Fixed line:")
            print(fixed_line)
        else:
            print("Function call not found in line.")

prevFile = None
for l in open("out.txt"):
    if "error: too few arguments" in l:
        err = extract_error(l)
        if not err is None:
            fn = err["FunctionName"]
            # if not "religion.c" in err["Filename"]:
                # continue
            if fn in funcs:
                sig = funcs[fn]
                # print(err)
                # print(sig)
                if prevFile != err['Filename']:
                    print("-------------------------------------")
                    print(err['Filename'])
                    print("-------------------------------------")
                    prevFile = err['Filename']
                fix_error(err, sig)

save = True
# save = False
if save:
    for fileName in files:
        with open(fileName, "w") as f:
            for l in files[fileName]:
                f.write(l)
