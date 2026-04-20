# SimpleDemo

Collection of beginner C++ projects for class.

## Projects

### OrderReceipt (Part 1)

Simple order tracking system that generates a formatted store receipt.
Processes **one** purchase and **one** return, computes the subtotal, 8%
tax, and final amount due, then prints a bordered 80-character-wide
receipt to the screen and to `receipt.txt`.

Uses only: variables, `cin` / `getline`, arithmetic operations, strings,
`<iomanip>` formatting, and file output (no conditionals, loops,
user-defined functions, or structures).

- Source code: [`OrderReceipt/OrderReceipt.cpp`](OrderReceipt/OrderReceipt.cpp)
- Planning doc (variable table, layout sketch, pseudocode, explanation):
  [`OrderReceipt/PLANNING.md`](OrderReceipt/PLANNING.md)

#### How to build and run in Visual Studio

1. Open `OrderReceipt.sln` in Visual Studio.
2. Set the solution platform to **x64** (or Win32) and the configuration
   to **Debug** or **Release**.
3. Press **Ctrl + F5** to build and run.
4. Follow the on-screen prompts to enter the date, order number,
   purchased item, and returned item information.
5. A copy of the receipt will be written to `receipt.txt` in the project
   working directory.
