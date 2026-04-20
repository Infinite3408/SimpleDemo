# Order Tracking Receipt System — Problem Explanation (Part 1)

## In your own words

### What the program must do
The program is a simple order tracking system for a single customer
transaction. It collects information about **one purchased item** and
**one returned item**, performs the math needed to compute the amount
owed, and prints a neatly formatted 80-character-wide store receipt
both to the screen and to a file called `receipt.txt`. It uses only
the tools covered in class so far: variables, `cin` / `getline`,
arithmetic operators, strings, `<iomanip>` formatting, and `<fstream>`
file output. No conditionals, loops, user-defined functions, or
structures are used.

### What information must be collected
From the user (via `cin` / `getline`):
1. Today's date (string)
2. Order number (string)
3. Purchased item name (string)
4. Purchased item cost per item (double)
5. Purchased item quantity (int)
6. Returned item name (string)
7. Returned item cost per item (double)
8. Returned item quantity (int)

Hard-coded in the program:
- Store name (chosen by the programmer)
- Tax rate (8%)
- Receipt width (80 characters)

### What calculations must occur
| Step | Formula |
|------|---------|
| Purchase line total | `purchaseCostPerItem * purchaseQuantity` |
| Return line total   | `returnCostPerItem   * returnQuantity`   |
| Subtotal            | `purchaseLineTotal - returnLineTotal`    |
| Tax amount          | `subtotal * 0.08`                        |
| Final amount due    | `subtotal + taxAmount`                   |

### What the final receipt must display
A single 80-character-wide block bordered with `*` characters containing:
- Store name
- Date
- Order number
- Purchase section — item name, cost per item, quantity, total per item
- Return section   — item name, cost per item, quantity, total per item
- Subtotal of items
- Tax amount (8%)
- Final amount due

The same text is written to `receipt.txt` so there is a permanent record
of the transaction.

---

## Variable Planning Table

| Variable              | Type    | Source       | Purpose                                                |
|-----------------------|---------|--------------|--------------------------------------------------------|
| `STORE_NAME`          | string  | constant     | Name of the store printed on the receipt               |
| `TAX_RATE`            | double  | constant     | Sales-tax rate (0.08 = 8%)                             |
| `WIDTH`               | int     | constant     | Total receipt width in characters (80)                 |
| `INNER_WIDTH`         | int     | constant     | `WIDTH - 2` — space between left and right `*` borders |
| `date`                | string  | user input   | Date the program is run (MM/DD/YYYY)                   |
| `orderNumber`         | string  | user input   | Customer's order number                                |
| `purchasedItem`       | string  | user input   | Name of the purchased item                             |
| `purchaseCostPerItem` | double  | user input   | Price of one purchased item                            |
| `purchaseQuantity`    | int     | user input   | How many units of the purchased item                   |
| `returnedItem`        | string  | user input   | Name of the returned item                              |
| `returnCostPerItem`   | double  | user input   | Price of one returned item                             |
| `returnQuantity`      | int     | user input   | How many units of the returned item                   |
| `purchaseLineTotal`   | double  | calculated   | `purchaseCostPerItem * purchaseQuantity`               |
| `returnLineTotal`     | double  | calculated   | `returnCostPerItem   * returnQuantity`                 |
| `subtotal`            | double  | calculated   | `purchaseLineTotal - returnLineTotal`                  |
| `taxAmount`           | double  | calculated   | `subtotal * TAX_RATE`                                  |
| `finalAmountDue`      | double  | calculated   | `subtotal + taxAmount`                                 |
| `border`              | string  | built        | `"****...*"` — 80 asterisks                            |
| `divider`             | string  | built        | `"*-----...-*"` — section divider inside borders       |
| `blankLine`           | string  | built        | `"*  (spaces)  *"` — blank bordered line               |
| `outFile`             | ofstream| created      | File stream that writes to `receipt.txt`               |

---

## Receipt Layout Sketch

Each row below is exactly **80 characters** wide, bordered by `*`.

```
********************************************************************************
*                                                                              *
*                         BRONCO VALLEY GENERAL STORE                          *
*                                                                              *
* Date:         04/20/2026                                                     *
* Order #:      A1001                                                          *
*------------------------------------------------------------------------------*
* PURCHASE                                                                     *
*   Item Name:       Wireless Mouse                                            *
*   Cost per Item:   $   19.99                                                 *
*   Quantity:        2                                                         *
*   Total per Item:  $   39.98                                                 *
*                                                                              *
* RETURN                                                                       *
*   Item Name:       USB-C Cable                                               *
*   Cost per Item:   $    8.50                                                 *
*   Quantity:        1                                                         *
*   Total per Item:  $   -8.50                                                 *
*------------------------------------------------------------------------------*
* Subtotal:            $   31.48                                               *
* Tax (8%):            $    2.52                                               *
* Final Amount Due:    $   34.00                                               *
*                                                                              *
* Thank you for shopping with us!                                              *
*                                                                              *
********************************************************************************
```

---

## Pseudocode

```
BEGIN program

    // --- Constants ---
    SET storeName        = "BRONCO VALLEY GENERAL STORE"
    SET taxRate          = 0.08
    SET receiptWidth     = 80

    // --- Collect input from the user ---
    PROMPT  "Enter today's date (MM/DD/YYYY): "
    READ    date                             (getline)
    PROMPT  "Enter the order number: "
    READ    orderNumber                      (getline)

    PROMPT  "Enter the purchased item name: "
    READ    purchasedItem                    (getline)
    PROMPT  "Enter the cost per item: $"
    READ    purchaseCostPerItem              (cin)
    PROMPT  "Enter the quantity purchased: "
    READ    purchaseQuantity                 (cin)

    PROMPT  "Enter the returned item name: "
    READ    returnedItem                     (getline)
    PROMPT  "Enter the cost per item: $"
    READ    returnCostPerItem                (cin)
    PROMPT  "Enter the quantity returned: "
    READ    returnQuantity                   (cin)

    // --- Do the math ---
    SET purchaseLineTotal = purchaseCostPerItem * purchaseQuantity
    SET returnLineTotal   = returnCostPerItem   * returnQuantity
    SET subtotal          = purchaseLineTotal - returnLineTotal
    SET taxAmount         = subtotal * taxRate
    SET finalAmountDue    = subtotal + taxAmount

    // --- Format every money value as "$   19.99" -----
    FORMAT purchaseCostPerItem, returnCostPerItem,
           purchaseLineTotal,    returnLineTotal (as negative),
           subtotal, taxAmount, finalAmountDue
        USING  fixed, setprecision(2), setw(8)

    // --- Build each 80-character row of the receipt ---
    BUILD border      = 80 '*' characters
    BUILD blankLine   = "*" + 78 spaces + "*"
    BUILD divider     = "*" + 78 '-' + "*"
    BUILD centered storeName row
    BUILD "Date:"        row
    BUILD "Order #:"     row
    BUILD "PURCHASE" label row
    BUILD purchase item, cost, qty, total rows
    BUILD "RETURN"   label row
    BUILD return item, cost, qty, total rows
    BUILD "Subtotal:"          row
    BUILD "Tax (8%):"          row
    BUILD "Final Amount Due:"  row
    BUILD "Thank you..."       row

    // --- Assemble full receipt in memory ---
    APPEND all rows, separated by newlines, into receipt text

    // --- Output to screen ---
    PRINT receipt text to cout

    // --- Output to file ---
    OPEN   ofstream outFile ("receipt.txt")
    WRITE  receipt text to outFile
    CLOSE  outFile

END program
```
