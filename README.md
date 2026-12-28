# Two-Pass Assembler

An assembler written in ANSI C (C90) for a small assembly language with 12-bit machine words. It expands macros, checks the syntax, builds a symbol table and writes the machine code in base64.

Developed by a team of two in the Systems Programming Laboratory course at the Open University of Israel.

## How it works

1. **Macro expansion** (`macro.c`): replaces macro calls with their content, removes comments and empty lines, and writes the result to a `.am` file.
2. **First pass** (`createTable.c`, `checkValid.c`): checks every line, reports errors with line numbers and builds the symbol table with the address of each label.
3. **Second pass** (`finalPass.c`): encodes each instruction and its operands into 12-bit words, using the symbol table.
4. **Output** (`base64.c`): writes each 12-bit word as two base64 characters.

If a file has errors, all the errors found in it are printed and no output files are created for it.

## Build and run

Requires `gcc` and `make`.

```bash
make
./myproject examples/demo
```

Pass file names without the `.as` extension. Several files can be given in one run.

## Output files

| File | Content |
|---|---|
| `.am` | Source after macro expansion |
| `.ob` | Number of instruction words and data words, then the machine code |
| `.ent` | Labels declared with `.entry`, and their addresses |
| `.ext` | Every use of a label declared with `.extern`, and its address |

`.ent` and `.ext` are created only when they are needed.

## Example

`examples/demo.as`:

```
mcro bump
inc @r1
mov @r1,TOTAL
endmcro
.extern PRINT
.entry MAIN
MAIN: mov 5,@r1
bump
jsr PRINT
stop
TOTAL: .data 0
```

`demo.ob` starts with `11 1`: 11 instruction words and 1 data word. `demo.ent` contains `MAIN 100`, because programs are loaded at address 100. `demo.ext` contains `PRINT 109`, the address of the word where `PRINT` is used.

## The language

- **Instructions:** `mov`, `cmp`, `add`, `sub`, `lea`, `not`, `clr`, `inc`, `dec`, `jmp`, `bne`, `red`, `prn`, `jsr`, `rts`, `stop`
- **Directives:** `.data`, `.string`, `.entry`, `.extern`
- **Operands:** numbers, labels and the registers `@r0` to `@r7`
- **Macros:** `mcro name` ... `endmcro`
- **Comments:** lines that start with `;`

## Known limitations

- Strings cannot contain spaces or commas.
- A label that is defined twice is not reported.
- Line numbers in syntax errors refer to the `.am` file.
