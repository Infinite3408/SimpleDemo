// OrderReceipt.cpp
// Order Tracking Receipt System - Part 1
// Uses: variables, cin/getline, arithmetic, strings, iomanip, file output.
// No conditionals, loops, user-defined functions, or structures.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

int main()
{
    // ----- Program constants -----
    const string STORE_NAME  = "BRONCO VALLEY GENERAL STORE";
    const double TAX_RATE    = 0.08; // 8% sales tax
    const int    WIDTH       = 80;   // total receipt width (including borders)
    const int    INNER_WIDTH = WIDTH - 2; // space between the two '*' border chars

    // ----- Variables collected from the user -----
    string date;
    string orderNumber;
    string purchasedItem;
    string returnedItem;
    double purchaseCostPerItem = 0.0;
    int    purchaseQuantity    = 0;
    double returnCostPerItem   = 0.0;
    int    returnQuantity      = 0;

    // ----- Prompt the user -----
    cout << "==========================================" << endl;
    cout << "     Order Tracking Receipt System" << endl;
    cout << "==========================================" << endl << endl;

    cout << "Enter today's date (MM/DD/YYYY): ";
    getline(cin, date);

    cout << "Enter the order number: ";
    getline(cin, orderNumber);

    cout << endl << "--- Purchase information ---" << endl;
    cout << "Enter the purchased item name: ";
    getline(cin, purchasedItem);
    cout << "Enter the cost per item: $";
    cin  >> purchaseCostPerItem;
    cout << "Enter the quantity purchased: ";
    cin  >> purchaseQuantity;
    cin.ignore(10000, '\n'); // clear the newline so getline works next

    cout << endl << "--- Return information ---" << endl;
    cout << "Enter the returned item name: ";
    getline(cin, returnedItem);
    cout << "Enter the cost per item: $";
    cin  >> returnCostPerItem;
    cout << "Enter the quantity returned: ";
    cin  >> returnQuantity;
    cin.ignore(10000, '\n');

    // ----- Calculations -----
    double purchaseLineTotal = purchaseCostPerItem * purchaseQuantity;
    double returnLineTotal   = returnCostPerItem   * returnQuantity;
    double subtotal          = purchaseLineTotal - returnLineTotal;
    double taxAmount         = subtotal * TAX_RATE;
    double finalAmountDue    = subtotal + taxAmount;

    // ----- Helper strings used repeatedly in the receipt -----
    string border    = string(WIDTH, '*');
    string divider   = "*" + string(INNER_WIDTH, '-') + "*";
    string blankLine = "*" + string(INNER_WIDTH, ' ') + "*";

    // ----- Pre-format every money value into a "$  19.99" style string -----
    // Each amount is placed into an 8-character right-aligned slot so the
    // dollar column on the receipt lines up neatly.
    stringstream fCost1, fCost2, fTot1, fTot2, fSub, fTax, fDue;
    fCost1 << "$" << fixed << setprecision(2) << setw(8) << purchaseCostPerItem;
    fCost2 << "$" << fixed << setprecision(2) << setw(8) << returnCostPerItem;
    fTot1  << "$" << fixed << setprecision(2) << setw(8) << purchaseLineTotal;
    fTot2  << "$" << fixed << setprecision(2) << setw(8) << (-returnLineTotal);
    fSub   << "$" << fixed << setprecision(2) << setw(8) << subtotal;
    fTax   << "$" << fixed << setprecision(2) << setw(8) << taxAmount;
    fDue   << "$" << fixed << setprecision(2) << setw(8) << finalAmountDue;

    // ----- Build each receipt row as an 80-character string -----
    // Every row is "* " + (content padded with setw(INNER_WIDTH - 1)) + "*".
    //   total width = 1 + 1 + 77 + 1 = 80

    // Centered store name (leading/trailing spaces computed with arithmetic)
    int nameLen      = (int)STORE_NAME.length();
    int leftNamePad  = (INNER_WIDTH - nameLen) / 2;
    int rightNamePad = INNER_WIDTH - nameLen - leftNamePad;
    string nameRow   = "*" + string(leftNamePad, ' ') + STORE_NAME +
                       string(rightNamePad, ' ') + "*";

    stringstream dateRow, orderRow;
    dateRow  << "* " << left << setw(INNER_WIDTH - 1)
             << ("Date:         " + date) << "*";
    orderRow << "* " << left << setw(INNER_WIDTH - 1)
             << ("Order #:      " + orderNumber) << "*";

    // "PURCHASE" / "RETURN" section labels
    stringstream purchaseLabel, returnLabel;
    purchaseLabel << "* " << left << setw(INNER_WIDTH - 1) << "PURCHASE" << "*";
    returnLabel   << "* " << left << setw(INNER_WIDTH - 1) << "RETURN"   << "*";

    // Detail rows: left label in a 20-char slot, value filled to the end.
    stringstream pItemRow, pCostRow, pQtyRow, pTotRow;
    pItemRow << "* " << left << setw(INNER_WIDTH - 1)
             << ("  Item Name:       " + purchasedItem) << "*";
    pCostRow << "* " << left << setw(INNER_WIDTH - 1)
             << ("  Cost per Item:   " + fCost1.str()) << "*";
    stringstream pQtyText;
    pQtyText << "  Quantity:        " << purchaseQuantity;
    pQtyRow  << "* " << left << setw(INNER_WIDTH - 1) << pQtyText.str() << "*";
    pTotRow  << "* " << left << setw(INNER_WIDTH - 1)
             << ("  Total per Item:  " + fTot1.str()) << "*";

    stringstream rItemRow, rCostRow, rQtyRow, rTotRow;
    rItemRow << "* " << left << setw(INNER_WIDTH - 1)
             << ("  Item Name:       " + returnedItem) << "*";
    rCostRow << "* " << left << setw(INNER_WIDTH - 1)
             << ("  Cost per Item:   " + fCost2.str()) << "*";
    stringstream rQtyText;
    rQtyText << "  Quantity:        " << returnQuantity;
    rQtyRow  << "* " << left << setw(INNER_WIDTH - 1) << rQtyText.str() << "*";
    rTotRow  << "* " << left << setw(INNER_WIDTH - 1)
             << ("  Total per Item:  " + fTot2.str()) << "*";

    // Totals rows
    stringstream subRow, taxRow, dueRow;
    subRow << "* " << left << setw(INNER_WIDTH - 1)
           << ("Subtotal:            " + fSub.str()) << "*";
    taxRow << "* " << left << setw(INNER_WIDTH - 1)
           << ("Tax (8%):            " + fTax.str()) << "*";
    dueRow << "* " << left << setw(INNER_WIDTH - 1)
           << ("Final Amount Due:    " + fDue.str()) << "*";

    stringstream thanksRow;
    thanksRow << "* " << left << setw(INNER_WIDTH - 1)
              << "Thank you for shopping with us!" << "*";

    // ----- Assemble the full receipt -----
    stringstream receipt;
    receipt << border             << "\n"
            << blankLine          << "\n"
            << nameRow            << "\n"
            << blankLine          << "\n"
            << dateRow.str()      << "\n"
            << orderRow.str()     << "\n"
            << divider            << "\n"
            << purchaseLabel.str()<< "\n"
            << pItemRow.str()     << "\n"
            << pCostRow.str()     << "\n"
            << pQtyRow.str()      << "\n"
            << pTotRow.str()      << "\n"
            << blankLine          << "\n"
            << returnLabel.str()  << "\n"
            << rItemRow.str()     << "\n"
            << rCostRow.str()     << "\n"
            << rQtyRow.str()      << "\n"
            << rTotRow.str()      << "\n"
            << divider            << "\n"
            << subRow.str()       << "\n"
            << taxRow.str()       << "\n"
            << dueRow.str()       << "\n"
            << blankLine          << "\n"
            << thanksRow.str()    << "\n"
            << blankLine          << "\n"
            << border             << "\n";

    // ----- Output to screen -----
    cout << endl;
    cout << receipt.str();

    // ----- Output to receipt.txt -----
    ofstream outFile("receipt.txt");
    outFile << receipt.str();
    outFile.close();

    cout << endl << "Receipt has also been saved to receipt.txt" << endl;

    return 0;
}
