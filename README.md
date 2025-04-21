# TIPS Interpreter

A simple Pascal-like language interpreter written in C++ using Flex (lexical analyzer) and a recursive descent parser.

## Prerequisites

Before building the TIPS interpreter, make sure you have the following installed:

- **GCC/G++** (GNU Compiler Collection)
- **Flex** (Fast Lexical Analyzer Generator)
- **Make** (Build automation tool)


## Building the Interpreter

1. Clone or download the project files to your local machine
2. Navigate to the project directory
3. Run the make command to build the interpreter:

```bash
make
```

This will compile all source files and create an executable named `tips`.

## Running the Interpreter

### Basic Usage

To run a TIPS program, use the following command:

```bash
./tips <filename.pas>
```

### Command Line Options

The interpreter supports several command line options:

- `-p`: Toggle parse debugging output
- `-t`: Print the parse tree after successful parsing
- `-d`: Show tree deletion process
- `-s`: Print the symbol table after execution

Example with options:
```bash
./tips -t -s testing/1-hello.pas
```