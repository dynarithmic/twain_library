import argparse
import glob
import re
import sys
from pathlib import Path

LONG_MIN = -2147483648
LONG_MAX = 2147483647

RESOURCE_PATTERN = re.compile(
    r"^\s*([+-]?[0-9]+)(?:[ \t]+(.*))?$"
)


def check_resource_file(filename):
    errors = 0
    resource_ids = {}
    empty_count = 0

    print(f"\nChecking: {filename}")

    try:
        with open(filename, encoding="utf-8-sig") as resource_file:
            for line_number, line in enumerate(resource_file, 1):
                line = line.rstrip("\r\n")

                if not line.strip():
                    continue

                match = RESOURCE_PATTERN.fullmatch(line)
                if match is None:
                    print(f"  Line {line_number}: Invalid resource entry: {line!r}")
                    errors += 1
                    continue

                resource_id = int(match.group(1))
                description = match.group(2) or ""

                if not LONG_MIN <= resource_id <= LONG_MAX:
                    print(f"  Line {line_number}: Resource ID out of range: {resource_id}")
                    errors += 1
                    continue

                if resource_id in resource_ids:
                    print(f"  Line {line_number}: Duplicate resource ID {resource_id} "
                          f"(first defined on line {resource_ids[resource_id]})")
                    errors += 1
                else:
                    resource_ids[resource_id] = line_number

                if not description.strip():
                    empty_count += 1

    except (OSError, UnicodeError, ValueError) as exc:
        print(f"  Error reading resource file: {exc}")
        return errors + 1

    print(f"  Unique resource IDs: {len(resource_ids)}")
    print(f"  Empty descriptions:  {empty_count}")
    print(f"  Errors:              {errors}")

    if errors == 0:
        print("  Validation successful.")

    return errors


def expand_files(patterns):
    files = []
    seen = set()
    errors = 0

    for pattern in patterns:
        # Prefer an existing literal filename, even if it contains brackets.
        if Path(pattern).is_file():
            matches = [Path(pattern)]
        else:
            matches = [Path(name) for name in sorted(glob.glob(pattern))
                       if Path(name).is_file()]

        if not matches:
            print(f"No files found: {pattern}")
            errors += 1
            continue

        for filename in matches:
            key = filename.resolve()
            if key not in seen:
                seen.add(key)
                files.append(filename)

    return files, errors


def main():
    parser = argparse.ArgumentParser(
        description="DTWAIN String Resource File Checker"
    )
    parser.add_argument(
        "files", nargs="+",
        help="Resource files or wildcard patterns to validate"
    )
    args = parser.parse_args()

    files, total_errors = expand_files(args.files)
    total_errors += sum(check_resource_file(filename) for filename in files)

    print(f"\nFiles checked: {len(files)}")
    print(f"Total errors: {total_errors}")
    return 1 if total_errors else 0


if __name__ == "__main__":
    sys.exit(main())
