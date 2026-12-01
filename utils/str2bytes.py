import sys

def main(string: str):
    try:
        byte_list = []
        for i in range(0, len(string)):
            byte_list.append(hex(ord(string[i])))

        print("char bytes[] = { " + ", ".join(byte_list) + " };")
    except Exception as e:
        print(f"Error: {e}")
        sys.exit(1)

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python str2bytes.py <string>")
        sys.exit(1)

    main(str(sys.argv[1]))