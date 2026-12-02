from argparse import ArgumentParser


def main():
    parser = ArgumentParser(description = "Advent of coding!")
    parser.add_argument("language", choices = ["python", "c"], help="execute all solutions by language (may invoke compilation)")
    args = parser.parse_args()

    if args.language == "c":
        print("Running all C programs")

    elif args.language == "python":
        print("Running all Python programs")

    else:
        print("No language provided!")

if __name__ == "__main__":
    main()
