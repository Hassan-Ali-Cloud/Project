/*
======================================================================
 SUPER MART  -  SMART BILLING SYSTEM
 Introduction to Computing - Lab Project (Fall 2026, A-7)
 Group No. 4

 PROJECT FEATURES
   1. Separate Cashier Panel with secure PIN login
   2. Separate Admin Panel with secure PIN login
   3. Item-name based billing from a pre-stored price list
   4. Live stock / inventory management with low-stock alerts
   5. Remove items and change quantities in the current bill
   6. 18% tax, 15% membership discount and validated coupon discounts
   7. Payment methods: Cash (with change), Card, Mobile Wallet
   8. Professional receipt printing with complete breakdown
   9. Daily sales dashboard, transaction history, product sales,
      receipt search, coupon creation and inventory restocking

 STRICT LIMITATIONS FOLLOWED
   - Only header used        : <iostream>
   - Only data types used    : int, float, double, char, bool, arrays
   - No user-defined functions, no classes, no structs, no std::string
   - Loops used              : for, while and do-while
   - Decisions used          : if-else and switch
======================================================================
*/

#include <iostream>
using namespace std;

int main()
{
    // All money values are printed with exactly two decimal places.
    cout.setf(ios::fixed);
    cout.precision(2);

    // ------------------------------------------------------------------
    // 1. PRODUCT CATALOGUE  (capacity: 20 products)
    //    Parallel arrays store name, price and available stock.
    // ------------------------------------------------------------------
    char itemName[20][20] = {
        "Rice",
        "Sugar",
        "Milk",
        "Bread",
        "Eggs",
        "Tea",
        "CookingOil",
        "Flour",
        "Salt",
        "Soap"
    };

    double itemPrice[20] = {
        350.00, 120.50, 180.00, 90.00, 240.00,
        420.00, 560.00, 210.00, 45.00, 130.00
    };

    int itemStock[20] = {
        40, 50, 35, 30, 60,
        25, 20, 40, 80, 45
    };

    int productCount = 10;
    int lowStockLimit = 10;

    // ------------------------------------------------------------------
    // 2. COUPON CATALOGUE  (capacity: 20 coupons)
    // ------------------------------------------------------------------
    int couponCode[20] = {
        100101, 100102, 100103, 100104, 100105
    };
    int couponPercent[20] = {
        5, 10, 15, 20, 25
    };
    int couponMinBill[20] = {
        0, 1000, 2000, 3000, 5000
    };
    bool couponUsed[20] = {false};
    int couponCount = 5;

    // Store rules
    double taxPercent = 18.0;
    double memberPercent = 15.0;

    // Login PINs
    int cashierPin = 1234;
    int adminPin = 2468;

    // ------------------------------------------------------------------
    // 3. CURRENT CART  (one bill / one customer at a time)
    // ------------------------------------------------------------------
    int cartItem[50];
    int cartQty[50];
    int cartCount = 0;

    // ------------------------------------------------------------------
    // 4. DAILY SALES LOG  (capacity: 100 receipts per run)
    // ------------------------------------------------------------------
    double saleSubtotal[100];
    double saleTax[100];
    double saleMemberDisc[100];
    double saleCouponDisc[100];
    double saleTotal[100];
    double saleCashGiven[100];
    double saleChange[100];
    int saleItems[100];
    int saleCouponCode[100];
    int saleCouponPct[100];
    bool saleWasMember[100];
    char salePayment[100];       // '1' = Cash, '2' = Card, '3' = Wallet

    int receiptCount = 0;

    // Running totals for the admin dashboard
    double totalSubtotal = 0.0;
    double totalTax = 0.0;
    double totalMemberDisc = 0.0;
    double totalCouponDisc = 0.0;
    double totalRevenue = 0.0;
    int totalItemsSold = 0;
    int memberBills = 0;
    int couponBills = 0;

    // Payment method totals
    int cashBills = 0;
    int cardBills = 0;
    int walletBills = 0;
    double cashRevenue = 0.0;
    double cardRevenue = 0.0;
    double walletRevenue = 0.0;

    // Product-wise sales figures
    int productQtySold[20] = {0};
    double productSales[20] = {0.0};

    // ------------------------------------------------------------------
    // 5. MAIN ACCESS PORTAL LOOP
    // ------------------------------------------------------------------
    bool systemRunning = true;

    while (systemRunning)
    {
        cout << "\n+======================================================================+\n";
        cout << "|                 SUPER MART  -  SMART BILLING SYSTEM                  |\n";
        cout << "|                   Point of Sale & Store Management                   |\n";
        cout << "|       Introduction to Computing - Lab Project (Fall 2026, A-7)       |\n";
        cout << "|                             Group No. 4                              |\n";
        cout << "|                                                                      |\n";
        cout << "+----------------------------------------------------------------------+\n";
        cout << "|             [1]  CASHIER LOGIN       -  Billing Counter              |\n";
        cout << "|             [2]  ADMIN LOGIN         -  Store Management             |\n";
        cout << "|                           [0]  EXIT SYSTEM                           |\n";
        cout << "+======================================================================+\n";
        cout << "  Enter choice: ";

        char portalInput[50];
        cin >> portalInput;
        char portalChoice = portalInput[0];
        if (portalInput[1] != '\0')
        {
            portalChoice = '?';
        }
        cout << "\n";

        switch (portalChoice)
        {
            // ==========================================================
            // PORTAL OPTION 1 : CASHIER LOGIN + CASHIER PANEL
            // ==========================================================
            case '1':
            {
                cout << "+----------------------------------------------------------------------+\n";
                cout << "|                     CASHIER LOGIN  -  COUNTER 01                     |\n";
                cout << "+----------------------------------------------------------------------+\n";

                bool cashierGranted = false;
                int loginAttempts = 0;

                do
                {
                    cout << "  Enter Cashier PIN (" << loginAttempts + 1 << "/3): ";
                    char pinInput[20];
                    cin >> pinInput;

                    int pinLen = 0;
                    while (pinInput[pinLen] != '\0')
                    {
                        pinLen++;
                    }

                    bool pinOk = true;
                    int enteredPin = 0;

                    if (pinLen < 1 || pinLen > 6)
                    {
                        pinOk = false;
                    }
                    if (pinOk)
                    {
                        for (int d = 0; d < pinLen; d++)
                        {
                            if (pinInput[d] < '0' || pinInput[d] > '9')
                            {
                                pinOk = false;
                                break;
                            }
                            enteredPin = enteredPin * 10 + (pinInput[d] - '0');
                        }
                    }

                    if (pinOk && enteredPin == cashierPin)
                    {
                        cashierGranted = true;
                    }
                    else
                    {
                        loginAttempts++;
                        if (loginAttempts < 3)
                        {
                            cout << "  Access denied! " << 3 - loginAttempts
                                 << " attempt(s) remaining.\n";
                        }
                    }
                } while (!cashierGranted && loginAttempts < 3);

                if (!cashierGranted)
                {
                    cout << "\n  Cashier login failed. Returning to Main Portal...\n";
                }
                else
                {
                    cout << "\n  Login successful. Welcome to the Cashier Panel!\n";

                    // ---------------- CASHIER PANEL LOOP ----------------
                    bool cashierLoggedIn = true;

                    while (cashierLoggedIn)
                    {
                        // Live current-bill figures for the header
                        int billItemCount = 0;
                        double billSubtotal = 0.0;
                        for (int i = 0; i < cartCount; i++)
                        {
                            billItemCount = billItemCount + cartQty[i];
                            billSubtotal = billSubtotal + itemPrice[cartItem[i]] * cartQty[i];
                        }

                        cout << "\n+======================================================================+\n";
                        cout << "|                     SUPER MART  -  CASHIER PANEL                     |\n";
                        cout << "|                          Billing Counter 01                          |\n";
                        cout << "+======================================================================+\n";
                        cout << "  Open Bill : " << billItemCount << " item(s) in " << cartCount
                             << " line(s)   |   Subtotal : Rs. " << billSubtotal << "\n";
                        cout << "  Tax : 18%   |   Membership : 15% OFF   |   Coupons : Accepted\n";
                        cout << "+----------------------------------------------------------------------+\n";
                        cout << "|  1. Show Price List & Stock        6. Checkout & Print Receipt       |\n";
                        cout << "|  2. Add Item to Bill               7. Cancel / Void Current Bill     |\n";
                        cout << "|  3. Remove Item from Bill          8. Cashier Shift Summary          |\n";
                        cout << "|  4. Change Item Quantity           0. Logout to Main Portal          |\n";
                        cout << "|  5. View Current Bill                                                |\n";
                        cout << "+======================================================================+\n";
                        cout << "  Select option: ";

                        char cashierInput[50];
                        cin >> cashierInput;
                        char cashierChoice = cashierInput[0];
                        if (cashierInput[1] != '\0')
                        {
                            cashierChoice = '?';
                        }
                        cout << "\n";

                        switch (cashierChoice)
                        {
                            // ==========================================
                            // CASHIER 1 : SHOW PRICE LIST & STOCK
                            // ==========================================
                            case '1':
                            {
                                cout << "  ----------------------------------------------------------------------\n";
                                cout << "                         PRODUCT CATALOGUE & STOCK\n";
                                cout << "  ----------------------------------------------------------------------\n";
                                cout << "  #   ITEM                      PRICE  STOCK\n";
                                cout << "  --  ----------------  -------------  ----------\n";

                                for (int i = 0; i < productCount; i++)
                                {
                                    int nameLen = 0;
                                    while (itemName[i][nameLen] != '\0')
                                    {
                                        nameLen++;
                                    }

                                    int whole = (int)itemPrice[i];
                                    int wholeDigits = 0;
                                    if (whole == 0)
                                    {
                                        wholeDigits = 1;
                                    }
                                    while (whole > 0)
                                    {
                                        wholeDigits++;
                                        whole = whole / 10;
                                    }
                                    int priceLen = wholeDigits + 7;

                                    cout << "  ";
                                    if (i + 1 < 10)
                                    {
                                        cout << "0";
                                    }
                                    cout << i + 1 << "  " << itemName[i];
                                    for (int sp = nameLen; sp < 16; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << "  ";
                                    for (int sp = priceLen; sp < 13; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << "Rs. " << itemPrice[i] << "  "
                                         << itemStock[i] << " units";
                                    if (itemStock[i] == 0)
                                    {
                                        cout << "   [OUT OF STOCK]";
                                    }
                                    else if (itemStock[i] <= lowStockLimit)
                                    {
                                        cout << "   [LOW STOCK]";
                                    }
                                    cout << "\n";
                                }

                                cout << "  ----------------------------------------------------------------------\n";
                                cout << "  Low-stock alert is shown when stock is " << lowStockLimit
                                     << " units or less.\n";
                                break;
                            }

                            // ==========================================
                            // CASHIER 2 : ADD ITEM TO BILL
                            // ==========================================
                            case '2':
                            {
                                if (cartCount >= 50)
                                {
                                    cout << "  The current bill is full (50 item lines). "
                                         << "Please checkout first.\n";
                                }
                                else
                                {
                                    cout << "  ---------------------- ADD ITEM TO BILL ------------------------------\n";
                                    cout << "  #   ITEM                      PRICE  STOCK\n";
                                    cout << "  --  ----------------  -------------  ----------\n";

                                    for (int i = 0; i < productCount; i++)
                                    {
                                        int nameLen = 0;
                                        while (itemName[i][nameLen] != '\0')
                                        {
                                            nameLen++;
                                        }

                                        int whole = (int)itemPrice[i];
                                        int wholeDigits = 0;
                                        if (whole == 0)
                                        {
                                            wholeDigits = 1;
                                        }
                                        while (whole > 0)
                                        {
                                            wholeDigits++;
                                            whole = whole / 10;
                                        }
                                        int priceLen = wholeDigits + 7;

                                        cout << "  ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << "  " << itemName[i];
                                        for (int sp = nameLen; sp < 16; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "  ";
                                        for (int sp = priceLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << itemPrice[i] << "  "
                                             << itemStock[i] << " units";
                                        if (itemStock[i] == 0)
                                        {
                                            cout << "   [OUT OF STOCK]";
                                        }
                                        else if (itemStock[i] <= lowStockLimit)
                                        {
                                            cout << "   [LOW STOCK]";
                                        }
                                        cout << "\n";
                                    }
                                    cout << "  ----------------------------------------------------------------------\n";

                                    char inputName[50];
                                    cout << "  Enter item name (or 0 to cancel): ";
                                    cin >> inputName;

                                    if (inputName[0] == '0' && inputName[1] == '\0')
                                    {
                                        cout << "  Add item cancelled.\n";
                                    }
                                    else
                                    {
                                        // Search the product catalogue (case-insensitive)
                                        int found = -1;
                                        for (int p = 0; p < productCount && found == -1; p++)
                                        {
                                            bool same = true;
                                            int k = 0;
                                            while (same && (itemName[p][k] != '\0' ||
                                                            inputName[k] != '\0'))
                                            {
                                                char a = itemName[p][k];
                                                char b = inputName[k];
                                                if (a >= 'A' && a <= 'Z')
                                                {
                                                    a = a - 'A' + 'a';
                                                }
                                                if (b >= 'A' && b <= 'Z')
                                                {
                                                    b = b - 'A' + 'a';
                                                }
                                                if (a != b)
                                                {
                                                    same = false;
                                                }
                                                k++;
                                            }
                                            if (same)
                                            {
                                                found = p;
                                            }
                                        }

                                        if (found == -1)
                                        {
                                            cout << "  Item not found in the price list! "
                                                 << "Please choose an item from the catalogue.\n";
                                        }
                                        else if (itemStock[found] == 0)
                                        {
                                            cout << "  Sorry! " << itemName[found]
                                                 << " is out of stock.\n";
                                        }
                                        else
                                        {
                                            char qtyInput[20];
                                            int qty = 0;
                                            bool qtyIsNumber = true;
                                            int qtyLen = 0;

                                            cout << "  Enter quantity of " << itemName[found]
                                                 << " (1-200, available stock " << itemStock[found]
                                                 << "): ";
                                            cin >> qtyInput;

                                            while (qtyInput[qtyLen] != '\0')
                                            {
                                                qtyLen++;
                                            }
                                            if (qtyLen < 1 || qtyLen > 4)
                                            {
                                                qtyIsNumber = false;
                                            }
                                            if (qtyIsNumber)
                                            {
                                                for (int d = 0; d < qtyLen; d++)
                                                {
                                                    if (qtyInput[d] < '0' || qtyInput[d] > '9')
                                                    {
                                                        qtyIsNumber = false;
                                                        break;
                                                    }
                                                    qty = qty * 10 + (qtyInput[d] - '0');
                                                }
                                            }

                                            if (!qtyIsNumber || qty < 1 || qty > 200)
                                            {
                                                cout << "  Invalid quantity! Enter a whole number "
                                                     << "between 1 and 200.\n";
                                            }
                                            else if (qty > itemStock[found])
                                            {
                                                cout << "  Insufficient stock! Only "
                                                     << itemStock[found] << " unit(s) of "
                                                     << itemName[found] << " are available.\n";
                                            }
                                            else
                                            {
                                                // Is this product already in the current bill?
                                                int existing = -1;
                                                for (int i = 0; i < cartCount; i++)
                                                {
                                                    if (cartItem[i] == found)
                                                    {
                                                        existing = i;
                                                    }
                                                }

                                                if (existing != -1)
                                                {
                                                    if (cartQty[existing] + qty > itemStock[found])
                                                    {
                                                        cout << "  Insufficient stock! You already have "
                                                             << cartQty[existing] << " unit(s) in the bill; "
                                                             << "only " << itemStock[found]
                                                             << " are available in total.\n";
                                                    }
                                                    else
                                                    {
                                                        cartQty[existing] = cartQty[existing] + qty;
                                                        cout << "  Updated " << itemName[found]
                                                             << " quantity to " << cartQty[existing]
                                                             << " (line total Rs. "
                                                             << itemPrice[found] * cartQty[existing]
                                                             << ").\n";
                                                    }
                                                }
                                                else
                                                {
                                                    cartItem[cartCount] = found;
                                                    cartQty[cartCount] = qty;
                                                    cartCount++;
                                                    cout << "  Added " << qty << " x "
                                                         << itemName[found] << " (Rs. "
                                                         << itemPrice[found] * qty
                                                         << ") to the bill.\n";
                                                }
                                            }
                                        }
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // CASHIER 3 : REMOVE ITEM FROM BILL
                            // ==========================================
                            case '3':
                            {
                                if (cartCount == 0)
                                {
                                    cout << "  The current bill is empty. Nothing to remove.\n";
                                }
                                else
                                {
                                    cout << "  --------------------- CURRENT BILL ITEMS -----------------------------\n";
                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        cout << "   ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << ". " << itemName[cartItem[i]]
                                             << " x " << cartQty[i] << "   (Rs. "
                                             << itemPrice[cartItem[i]] * cartQty[i] << ")\n";
                                    }
                                    cout << "  ----------------------------------------------------------------------\n";

                                    char removeName[50];
                                    cout << "  Enter item name to remove (or 0 to cancel): ";
                                    cin >> removeName;

                                    if (removeName[0] == '0' && removeName[1] == '\0')
                                    {
                                        cout << "  Remove item cancelled.\n";
                                    }
                                    else
                                    {
                                        int removeIndex = -1;
                                        for (int i = 0; i < cartCount && removeIndex == -1; i++)
                                        {
                                            bool same = true;
                                            int k = 0;
                                            while (same &&
                                                   (itemName[cartItem[i]][k] != '\0' ||
                                                    removeName[k] != '\0'))
                                            {
                                                char a = itemName[cartItem[i]][k];
                                                char b = removeName[k];
                                                if (a >= 'A' && a <= 'Z')
                                                {
                                                    a = a - 'A' + 'a';
                                                }
                                                if (b >= 'A' && b <= 'Z')
                                                {
                                                    b = b - 'A' + 'a';
                                                }
                                                if (a != b)
                                                {
                                                    same = false;
                                                }
                                                k++;
                                            }
                                            if (same)
                                            {
                                                removeIndex = i;
                                            }
                                        }

                                        if (removeIndex == -1)
                                        {
                                            cout << "  That item is not present in the current bill.\n";
                                        }
                                        else
                                        {
                                            cout << "  Removed " << itemName[cartItem[removeIndex]]
                                                 << " (Qty " << cartQty[removeIndex]
                                                 << ", value Rs. "
                                                 << itemPrice[cartItem[removeIndex]] *
                                                        cartQty[removeIndex]
                                                 << ") from the bill.\n";

                                            for (int i = removeIndex; i < cartCount - 1; i++)
                                            {
                                                cartItem[i] = cartItem[i + 1];
                                                cartQty[i] = cartQty[i + 1];
                                            }
                                            cartCount--;
                                        }
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // CASHIER 4 : CHANGE ITEM QUANTITY
                            // ==========================================
                            case '4':
                            {
                                if (cartCount == 0)
                                {
                                    cout << "  The current bill is empty. Add items first.\n";
                                }
                                else
                                {
                                    cout << "  --------------------- CURRENT BILL ITEMS -----------------------------\n";
                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        cout << "   ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << ". " << itemName[cartItem[i]]
                                             << " x " << cartQty[i] << "   (Rs. "
                                             << itemPrice[cartItem[i]] * cartQty[i] << ")\n";
                                    }
                                    cout << "  ----------------------------------------------------------------------\n";

                                    char editName[50];
                                    cout << "  Enter item name to edit quantity (or 0 to cancel): ";
                                    cin >> editName;

                                    if (editName[0] == '0' && editName[1] == '\0')
                                    {
                                        cout << "  Quantity change cancelled.\n";
                                    }
                                    else
                                    {
                                        int editIndex = -1;
                                        for (int i = 0; i < cartCount && editIndex == -1; i++)
                                        {
                                            bool same = true;
                                            int k = 0;
                                            while (same &&
                                                   (itemName[cartItem[i]][k] != '\0' ||
                                                    editName[k] != '\0'))
                                            {
                                                char a = itemName[cartItem[i]][k];
                                                char b = editName[k];
                                                if (a >= 'A' && a <= 'Z')
                                                {
                                                    a = a - 'A' + 'a';
                                                }
                                                if (b >= 'A' && b <= 'Z')
                                                {
                                                    b = b - 'A' + 'a';
                                                }
                                                if (a != b)
                                                {
                                                    same = false;
                                                }
                                                k++;
                                            }
                                            if (same)
                                            {
                                                editIndex = i;
                                            }
                                        }

                                        if (editIndex == -1)
                                        {
                                            cout << "  That item is not present in the current bill.\n";
                                        }
                                        else
                                        {
                                            char newQtyInput[20];
                                            int newQty = 0;
                                            bool qtyIsNumber = true;
                                            int qtyLen = 0;

                                            cout << "  Enter new quantity for "
                                                 << itemName[cartItem[editIndex]]
                                                 << " (1-200, stock " << itemStock[cartItem[editIndex]]
                                                 << ", 0 removes item): ";
                                            cin >> newQtyInput;

                                            while (newQtyInput[qtyLen] != '\0')
                                            {
                                                qtyLen++;
                                            }
                                            if (qtyLen < 1 || qtyLen > 4)
                                            {
                                                qtyIsNumber = false;
                                            }
                                            if (qtyIsNumber)
                                            {
                                                for (int d = 0; d < qtyLen; d++)
                                                {
                                                    if (newQtyInput[d] < '0' ||
                                                        newQtyInput[d] > '9')
                                                    {
                                                        qtyIsNumber = false;
                                                        break;
                                                    }
                                                    newQty = newQty * 10 + (newQtyInput[d] - '0');
                                                }
                                            }

                                            if (!qtyIsNumber || newQty < 0 || newQty > 200)
                                            {
                                                cout << "  Invalid quantity! Enter a whole number "
                                                     << "between 0 and 200.\n";
                                            }
                                            else if (newQty == 0)
                                            {
                                                cout << "  Removed "
                                                     << itemName[cartItem[editIndex]]
                                                     << " from the bill.\n";
                                                for (int i = editIndex; i < cartCount - 1; i++)
                                                {
                                                    cartItem[i] = cartItem[i + 1];
                                                    cartQty[i] = cartQty[i + 1];
                                                }
                                                cartCount--;
                                            }
                                            else if (newQty > itemStock[cartItem[editIndex]])
                                            {
                                                cout << "  Insufficient stock! Only "
                                                     << itemStock[cartItem[editIndex]]
                                                     << " unit(s) are available.\n";
                                            }
                                            else
                                            {
                                                cartQty[editIndex] = newQty;
                                                cout << "  Quantity updated: "
                                                     << itemName[cartItem[editIndex]] << " x "
                                                     << newQty << " (line total Rs. "
                                                     << itemPrice[cartItem[editIndex]] * newQty
                                                     << ").\n";
                                            }
                                        }
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // CASHIER 5 : VIEW CURRENT BILL
                            // ==========================================
                            case '5':
                            {
                                if (cartCount == 0)
                                {
                                    cout << "  The current bill is empty. Add items first.\n";
                                }
                                else
                                {
                                    double subtotal = 0.0;
                                    int billItems = 0;

                                    cout << "  ------------------------ CURRENT BILL --------------------------------\n";
                                    cout << "  #   ITEM                QTY     UNIT PRICE     LINE TOTAL\n";
                                    cout << "  --  ----------------  -----  -------------  -------------\n";

                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        double lineTotal = itemPrice[cartItem[i]] * cartQty[i];
                                        subtotal = subtotal + lineTotal;
                                        billItems = billItems + cartQty[i];

                                        int nameLen = 0;
                                        while (itemName[cartItem[i]][nameLen] != '\0')
                                        {
                                            nameLen++;
                                        }
                                        int whole = (int)itemPrice[cartItem[i]];
                                        int wholeDigits = 0;
                                        if (whole == 0)
                                        {
                                            wholeDigits = 1;
                                        }
                                        while (whole > 0)
                                        {
                                            wholeDigits++;
                                            whole = whole / 10;
                                        }
                                        int priceLen = wholeDigits + 7;

                                        int wholeLine = (int)lineTotal;
                                        int lineDigits = 0;
                                        if (wholeLine == 0)
                                        {
                                            lineDigits = 1;
                                        }
                                        while (wholeLine > 0)
                                        {
                                            lineDigits++;
                                            wholeLine = wholeLine / 10;
                                        }
                                        int lineLen = lineDigits + 7;

                                        int qtyVal = cartQty[i];
                                        int qtyDigits = 0;
                                        while (qtyVal > 0)
                                        {
                                            qtyDigits++;
                                            qtyVal = qtyVal / 10;
                                        }

                                        cout << "  ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << "  " << itemName[cartItem[i]];
                                        for (int sp = nameLen; sp < 16; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "  ";
                                        for (int sp = qtyDigits; sp < 5; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << cartQty[i] << "  ";
                                        for (int sp = priceLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << itemPrice[cartItem[i]] << "  ";
                                        for (int sp = lineLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << lineTotal << "\n";
                                    }

                                    cout << "  --  ----------------  -----  -------------  -------------\n";
                                    double estTax = (int)(subtotal * taxPercent / 100.0 * 100.0 + 0.5000001) / 100.0;

                                    cout << "  Total Items      : " << billItems << "\n";
                                    cout << "  Items Subtotal   : Rs. " << subtotal << "\n";
                                    cout << "  Tax (18%)        : Rs. " << estTax << "\n";
                                    cout << "  Estimated Total  : Rs. " << subtotal + estTax << "\n";
                                    cout << "  (Membership and coupon discounts are applied at checkout.)\n";
                                }
                                break;
                            }

                            // ==========================================
                            // CASHIER 6 : CHECKOUT AND PRINT RECEIPT
                            // ==========================================
                            case '6':
                            {
                                if (cartCount == 0)
                                {
                                    cout << "  The current bill is empty. Add items before checkout.\n";
                                }
                                else if (receiptCount >= 100)
                                {
                                    cout << "  Daily receipt limit (100 bills) reached. "
                                         << "Please restart the system for a new day.\n";
                                }
                                else
                                {
                                    cout << "  ======================== CHECKOUT - BILL CONFIRMATION ================\n";
                                    cout << "  #   ITEM                QTY     UNIT PRICE     LINE TOTAL\n";
                                    cout << "  --  ----------------  -----  -------------  -------------\n";

                                    double subtotal = 0.0;
                                    int billItems = 0;

                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        double lineTotal = itemPrice[cartItem[i]] * cartQty[i];
                                        subtotal = subtotal + lineTotal;
                                        billItems = billItems + cartQty[i];

                                        int nameLen = 0;
                                        while (itemName[cartItem[i]][nameLen] != '\0')
                                        {
                                            nameLen++;
                                        }
                                        int whole = (int)itemPrice[cartItem[i]];
                                        int wholeDigits = 0;
                                        if (whole == 0)
                                        {
                                            wholeDigits = 1;
                                        }
                                        while (whole > 0)
                                        {
                                            wholeDigits++;
                                            whole = whole / 10;
                                        }
                                        int priceLen = wholeDigits + 7;

                                        int wholeLine = (int)lineTotal;
                                        int lineDigits = 0;
                                        if (wholeLine == 0)
                                        {
                                            lineDigits = 1;
                                        }
                                        while (wholeLine > 0)
                                        {
                                            lineDigits++;
                                            wholeLine = wholeLine / 10;
                                        }
                                        int lineLen = lineDigits + 7;

                                        int qtyVal = cartQty[i];
                                        int qtyDigits = 0;
                                        while (qtyVal > 0)
                                        {
                                            qtyDigits++;
                                            qtyVal = qtyVal / 10;
                                        }

                                        cout << "  ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << "  " << itemName[cartItem[i]];
                                        for (int sp = nameLen; sp < 16; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "  ";
                                        for (int sp = qtyDigits; sp < 5; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << cartQty[i] << "  ";
                                        for (int sp = priceLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << itemPrice[cartItem[i]] << "  ";
                                        for (int sp = lineLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << lineTotal << "\n";
                                    }

                                    cout << "  --  ----------------  -----  -------------  -------------\n";
                                    cout << "  Items Subtotal : Rs. " << subtotal << "\n";

                                    // -------------------- Membership --------------------
                                    char memberInput[50];
                                    char memberChoice;
                                    bool isMember = false;

                                    cout << "  Does the customer have a membership? (y/n): ";
                                    cin >> memberInput;
                                    memberChoice = memberInput[0];
                                    while (memberInput[1] != '\0' ||
                                           (memberChoice != 'y' && memberChoice != 'Y' &&
                                            memberChoice != 'n' && memberChoice != 'N'))
                                    {
                                        cout << "  Invalid input! Please enter y or n: ";
                                        cin >> memberInput;
                                        memberChoice = memberInput[0];
                                    }
                                    if (memberChoice == 'y' || memberChoice == 'Y')
                                    {
                                        isMember = true;
                                    }

                                    // Tax is calculated first, then discounts apply.
                                    double tax = (int)(subtotal * taxPercent / 100.0 * 100.0 + 0.5000001) / 100.0;
                                    double grossTotal = subtotal + tax;
                                    double memberDiscount = 0.0;
                                    if (isMember)
                                    {
                                        memberDiscount =
                                            (int)(grossTotal * memberPercent / 100.0 * 100.0 + 0.5000001) / 100.0;
                                    }
                                    double afterMember = grossTotal - memberDiscount;

                                    // -------------------- Coupon --------------------
                                    bool couponApplied = false;
                                    bool couponDone = false;
                                    int usedCoupon = 0;
                                    int usedCouponPercent = 0;
                                    double couponDiscount = 0.0;
                                    char couponInput[50];

                                    cout << "  Enter coupon code (6 digits) or 0 if none: ";

                                    while (!couponDone)
                                    {
                                        cin >> couponInput;

                                        if (couponInput[0] == '0' && couponInput[1] == '\0')
                                        {
                                            couponDone = true;
                                            cout << "  No coupon applied.\n";
                                        }
                                        else
                                        {
                                            int clen = 0;
                                            while (couponInput[clen] != '\0')
                                            {
                                                clen++;
                                            }

                                            bool formatOk = true;
                                            if (clen != 6)
                                            {
                                                formatOk = false;
                                            }

                                            int couponNumber = 0;
                                            if (formatOk)
                                            {
                                                for (int d = 0; d < 6; d++)
                                                {
                                                    if (couponInput[d] < '0' ||
                                                        couponInput[d] > '9')
                                                    {
                                                        formatOk = false;
                                                        break;
                                                    }
                                                    couponNumber =
                                                        couponNumber * 10 + (couponInput[d] - '0');
                                                }
                                            }

                                            if (!formatOk)
                                            {
                                                cout << "  Invalid coupon! A coupon must be exactly "
                                                     << "6 digits.\n";
                                                cout << "  Enter another coupon code or 0 to skip: ";
                                            }
                                            else
                                            {
                                                int couponIndex = -1;
                                                for (int c = 0; c < couponCount; c++)
                                                {
                                                    if (couponCode[c] == couponNumber)
                                                    {
                                                        couponIndex = c;
                                                    }
                                                }

                                                if (couponIndex == -1)
                                                {
                                                    cout << "  Invalid coupon! Code " << couponNumber
                                                         << " is not recognised.\n";
                                                    cout << "  Enter another coupon code or 0 to skip: ";
                                                }
                                                else if (couponUsed[couponIndex])
                                                {
                                                    cout << "  Coupon " << couponNumber
                                                         << " has already been used today.\n";
                                                    cout << "  Enter another coupon code or 0 to skip: ";
                                                }
                                                else if (subtotal < couponMinBill[couponIndex])
                                                {
                                                    cout << "  Coupon " << couponNumber
                                                         << " needs a minimum subtotal of Rs. "
                                                         << (double)couponMinBill[couponIndex]
                                                         << " (current subtotal is Rs. " << subtotal
                                                         << ").\n";
                                                    cout << "  Enter another coupon code or 0 to skip: ";
                                                }
                                                else
                                                {
                                                    couponApplied = true;
                                                    usedCoupon = couponNumber;
                                                    usedCouponPercent = couponPercent[couponIndex];
                                                    couponDiscount =
                                                        (int)(afterMember * usedCouponPercent /
                                                                  100.0 * 100.0 +
                                                              0.5000001) /
                                                        100.0;
                                                    couponUsed[couponIndex] = true;
                                                    couponDone = true;
                                                    cout << "  Coupon " << couponNumber
                                                         << " accepted! " << usedCouponPercent
                                                         << "% discount applied.\n";
                                                }
                                            }
                                        }
                                    }

                                    double grandTotal = afterMember - couponDiscount;
                                    if (grandTotal < 0.0)
                                    {
                                        grandTotal = 0.0;
                                    }

                                    // -------------------- Payment method --------------------
                                    char payChoice = '?';
                                    char payInput[50];

                                    do
                                    {
                                        cout << "\n  Payment Method:\n";
                                        cout << "    1. Cash\n";
                                        cout << "    2. Debit / Credit Card\n";
                                        cout << "    3. Mobile Wallet\n";
                                        cout << "  Select payment method (1-3): ";
                                        cin >> payInput;
                                        payChoice = payInput[0];
                                        if (payInput[1] != '\0' ||
                                            (payChoice != '1' && payChoice != '2' &&
                                             payChoice != '3'))
                                        {
                                            payChoice = '?';
                                            cout << "  Invalid payment method! Please try again.\n";
                                        }
                                    } while (payChoice == '?');

                                    double cashGiven = grandTotal;
                                    double change = 0.0;

                                    if (payChoice == '1')
                                    {
                                        bool cashOk = false;
                                        while (!cashOk)
                                        {
                                            cout << "  Amount due is Rs. " << grandTotal
                                                 << ". Cash received: Rs. ";
                                            char cashInput[50];
                                            cin >> cashInput;

                                            int cashLen = 0;
                                            while (cashInput[cashLen] != '\0')
                                            {
                                                cashLen++;
                                            }

                                            bool cashParseOk = true;
                                            if (cashLen < 1 || cashLen > 12)
                                            {
                                                cashParseOk = false;
                                            }

                                            bool seenDot = false;
                                            int fracCount = 0;
                                            int digitsCount = 0;
                                            double wholePart = 0.0;
                                            double fracPart = 0.0;
                                            double place = 0.1;

                                            for (int d = 0; d < cashLen; d++)
                                            {
                                                char ch = cashInput[d];
                                                if (ch >= '0' && ch <= '9')
                                                {
                                                    digitsCount++;
                                                    if (!seenDot)
                                                    {
                                                        wholePart =
                                                            wholePart * 10.0 + (ch - '0');
                                                    }
                                                    else
                                                    {
                                                        fracPart =
                                                            fracPart + (ch - '0') * place;
                                                        place = place / 10.0;
                                                        fracCount++;
                                                    }
                                                }
                                                else if (ch == '.' && !seenDot)
                                                {
                                                    seenDot = true;
                                                }
                                                else
                                                {
                                                    cashParseOk = false;
                                                }
                                            }

                                            if (digitsCount == 0 || fracCount > 2)
                                            {
                                                cashParseOk = false;
                                            }

                                            double parsedCash = wholePart + fracPart;

                                            if (!cashParseOk)
                                            {
                                                cout << "  Invalid amount! Enter a valid amount with "
                                                     << "up to 2 decimal places.\n";
                                            }
                                            else if (parsedCash + 0.0001 < grandTotal)
                                            {
                                                cout << "  Insufficient cash! Please collect at least "
                                                     << "Rs. " << grandTotal << ".\n";
                                            }
                                            else
                                            {
                                                cashGiven = parsedCash;
                                                change = cashGiven - grandTotal;
                                                if (change < 0.005)
                                                {
                                                    change = 0.0;
                                                }
                                                cashOk = true;
                                            }
                                        }
                                    }

                                    // -------------------- Receipt --------------------
                                    double totalSavings = memberDiscount + couponDiscount;

                                    cout << "\n+======================================================================+\n";
                                    cout << "|                   SUPER MART  -  OFFICIAL RECEIPT                    |\n";
                                    cout << "+======================================================================+\n";
                                    cout << "  Receipt No : " << 1001 + receiptCount
                                         << "                                    Counter : 01\n";
                                    cout << "  Cashier    : Counter 01                              Status  : PAID\n";
                                    cout << "+----------------------------------------------------------------------+\n";
                                    cout << "  #   ITEM                QTY     UNIT PRICE     LINE TOTAL\n";
                                    cout << "  --  ----------------  -----  -------------  -------------\n";

                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        double lineTotal = itemPrice[cartItem[i]] * cartQty[i];

                                        int nameLen = 0;
                                        while (itemName[cartItem[i]][nameLen] != '\0')
                                        {
                                            nameLen++;
                                        }
                                        int whole = (int)itemPrice[cartItem[i]];
                                        int wholeDigits = 0;
                                        if (whole == 0)
                                        {
                                            wholeDigits = 1;
                                        }
                                        while (whole > 0)
                                        {
                                            wholeDigits++;
                                            whole = whole / 10;
                                        }
                                        int priceLen = wholeDigits + 7;

                                        int wholeLine = (int)lineTotal;
                                        int lineDigits = 0;
                                        if (wholeLine == 0)
                                        {
                                            lineDigits = 1;
                                        }
                                        while (wholeLine > 0)
                                        {
                                            lineDigits++;
                                            wholeLine = wholeLine / 10;
                                        }
                                        int lineLen = lineDigits + 7;

                                        int qtyVal = cartQty[i];
                                        int qtyDigits = 0;
                                        while (qtyVal > 0)
                                        {
                                            qtyDigits++;
                                            qtyVal = qtyVal / 10;
                                        }

                                        cout << "  ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << "  " << itemName[cartItem[i]];
                                        for (int sp = nameLen; sp < 16; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "  ";
                                        for (int sp = qtyDigits; sp < 5; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << cartQty[i] << "  ";
                                        for (int sp = priceLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << itemPrice[cartItem[i]] << "  ";
                                        for (int sp = lineLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << lineTotal << "\n";
                                    }

                                    cout << "  --  ----------------  -----  -------------  -------------\n";
                                    cout << "  Total Items               : " << billItems << "\n";
                                    cout << "  Subtotal                  : Rs. " << subtotal << "\n";
                                    cout << "  Tax (18%)                 : Rs. " << tax << "\n";
                                    cout << "  Gross Total               : Rs. " << grossTotal << "\n";

                                    if (isMember)
                                    {
                                        cout << "  Membership Discount (15%) : -Rs. "
                                             << memberDiscount << "\n";
                                    }
                                    else
                                    {
                                        cout << "  Membership Discount       : Not a member\n";
                                    }

                                    if (couponApplied)
                                    {
                                        cout << "  Coupon Discount (" << usedCoupon << ")  : -Rs. "
                                             << couponDiscount << "\n";
                                    }
                                    else
                                    {
                                        cout << "  Coupon Discount           : None\n";
                                    }

                                    cout << "  ----------------------------------------------------------------------\n";
                                    cout << "  AMOUNT PAYABLE            : Rs. " << grandTotal << "\n";

                                    if (payChoice == '1')
                                    {
                                        cout << "  Payment Method            : Cash\n";
                                        cout << "  Cash Received             : Rs. " << cashGiven << "\n";
                                        cout << "  Change Returned           : Rs. " << change << "\n";
                                    }
                                    else if (payChoice == '2')
                                    {
                                        cout << "  Payment Method            : Debit / Credit Card\n";
                                        cout << "  Amount Charged            : Rs. " << grandTotal << "\n";
                                    }
                                    else
                                    {
                                        cout << "  Payment Method            : Mobile Wallet\n";
                                        cout << "  Amount Charged            : Rs. " << grandTotal << "\n";
                                    }

                                    cout << "  Total Savings             : Rs. " << totalSavings << "\n";
                                    cout << "+======================================================================+\n";
                                    cout << "|         Thank you for shopping with us. Please visit again!          |\n";
                                    cout << "+======================================================================+\n";

                                    // -------------------- Save sale record --------------------
                                    saleSubtotal[receiptCount] = subtotal;
                                    saleTax[receiptCount] = tax;
                                    saleMemberDisc[receiptCount] = memberDiscount;
                                    saleCouponDisc[receiptCount] = couponDiscount;
                                    saleTotal[receiptCount] = grandTotal;
                                    saleCashGiven[receiptCount] = cashGiven;
                                    saleChange[receiptCount] = change;
                                    saleItems[receiptCount] = billItems;
                                    saleCouponCode[receiptCount] = usedCoupon;
                                    saleCouponPct[receiptCount] = usedCouponPercent;
                                    saleWasMember[receiptCount] = isMember;
                                    salePayment[receiptCount] = payChoice;
                                    receiptCount++;

                                    totalSubtotal = totalSubtotal + subtotal;
                                    totalTax = totalTax + tax;
                                    totalMemberDisc = totalMemberDisc + memberDiscount;
                                    totalCouponDisc = totalCouponDisc + couponDiscount;
                                    totalRevenue = totalRevenue + grandTotal;
                                    totalItemsSold = totalItemsSold + billItems;

                                    if (isMember)
                                    {
                                        memberBills++;
                                    }
                                    if (couponApplied)
                                    {
                                        couponBills++;
                                    }

                                    if (payChoice == '1')
                                    {
                                        cashBills++;
                                        cashRevenue = cashRevenue + grandTotal;
                                    }
                                    else if (payChoice == '2')
                                    {
                                        cardBills++;
                                        cardRevenue = cardRevenue + grandTotal;
                                    }
                                    else
                                    {
                                        walletBills++;
                                        walletRevenue = walletRevenue + grandTotal;
                                    }

                                    // Update stock and product-wise sales
                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        int p = cartItem[i];
                                        itemStock[p] = itemStock[p] - cartQty[i];
                                        productQtySold[p] = productQtySold[p] + cartQty[i];
                                        productSales[p] =
                                            productSales[p] + itemPrice[p] * cartQty[i];
                                    }

                                    cout << "\n  Sale saved as Receipt #" << 1000 + receiptCount
                                         << ". Bill cleared for the next customer.\n";

                                    // Low stock alerts after stock reduction
                                    bool anyAlert = false;
                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        int p = cartItem[i];
                                        if (itemStock[p] <= lowStockLimit)
                                        {
                                            if (!anyAlert)
                                            {
                                                cout << "\n  [INVENTORY ALERT] The following item(s) "
                                                     << "need restocking:\n";
                                                anyAlert = true;
                                            }
                                            cout << "   - " << itemName[p] << " : only "
                                                 << itemStock[p] << " unit(s) left";
                                            if (itemStock[p] == 0)
                                            {
                                                cout << "  [OUT OF STOCK]";
                                            }
                                            else
                                            {
                                                cout << "  [LOW STOCK]";
                                            }
                                            cout << "\n";
                                        }
                                    }
                                    if (anyAlert)
                                    {
                                        cout << "  Please inform the Admin to restock these items.\n";
                                    }

                                    cartCount = 0;
                                }
                                break;
                            }

                            // ==========================================
                            // CASHIER 7 : CANCEL / VOID CURRENT BILL
                            // ==========================================
                            case '7':
                            {
                                if (cartCount == 0)
                                {
                                    cout << "  The current bill is already empty.\n";
                                }
                                else
                                {
                                    int voidItems = 0;
                                    double voidSubtotal = 0.0;
                                    for (int i = 0; i < cartCount; i++)
                                    {
                                        voidItems = voidItems + cartQty[i];
                                        voidSubtotal =
                                            voidSubtotal +
                                            itemPrice[cartItem[i]] * cartQty[i];
                                    }

                                    cout << "  Current bill has " << voidItems << " item(s) worth Rs. "
                                         << voidSubtotal << ".\n";
                                    cout << "  Are you sure you want to void / cancel this bill? (y/n): ";

                                    char confirmInput[50];
                                    cin >> confirmInput;
                                    char confirmChoice = confirmInput[0];
                                    while (confirmInput[1] != '\0' ||
                                           (confirmChoice != 'y' && confirmChoice != 'Y' &&
                                            confirmChoice != 'n' && confirmChoice != 'N'))
                                    {
                                        cout << "  Invalid input! Please enter y or n: ";
                                        cin >> confirmInput;
                                        confirmChoice = confirmInput[0];
                                    }

                                    if (confirmChoice == 'y' || confirmChoice == 'Y')
                                    {
                                        cartCount = 0;
                                        cout << "  Bill voided. The cart has been cleared.\n";
                                    }
                                    else
                                    {
                                        cout << "  Void cancelled. The current bill is safe.\n";
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // CASHIER 8 : CASHIER SHIFT SUMMARY
                            // ==========================================
                            case '8':
                            {
                                cout << "  -------------------- CASHIER SHIFT SUMMARY  -  COUNTER 01 ------------\n";
                                cout << "  Bills Processed          : " << receiptCount << "\n";
                                cout << "  Items Sold               : " << totalItemsSold << "\n";
                                cout << "  Gross Sales (Subtotal)   : Rs. " << totalSubtotal << "\n";
                                cout << "  Tax Collected            : Rs. " << totalTax << "\n";
                                cout << "  Net Revenue              : Rs. " << totalRevenue << "\n";

                                if (receiptCount > 0)
                                {
                                    cout << "  Average Bill Value       : Rs. "
                                         << totalRevenue / receiptCount << "\n";
                                }
                                else
                                {
                                    cout << "  Average Bill Value       : Rs. 0.00\n";
                                    cout << "  No bills have been completed yet in this shift.\n";
                                }

                                cout << "  Membership Bills         : " << memberBills << "\n";
                                cout << "  Coupon Bills             : " << couponBills << "\n";
                                cout << "  Cash / Card / Wallet     : " << cashBills << " / "
                                     << cardBills << " / " << walletBills << "\n";
                                cout << "  Open Bill Lines          : " << cartCount << "\n";
                                cout << "  ----------------------------------------------------------------------\n";
                                break;
                            }

                            // ==========================================
                            // CASHIER 0 : LOGOUT
                            // ==========================================
                            case '0':
                            {
                                if (cartCount > 0)
                                {
                                    cout << "  WARNING: The current bill still has "
                                         << cartCount << " item line(s).\n";
                                    cout << "  Logout will discard this bill. Continue? (y/n): ";

                                    char logoutInput[50];
                                    cin >> logoutInput;
                                    char logoutChoice = logoutInput[0];
                                    while (logoutInput[1] != '\0' ||
                                           (logoutChoice != 'y' && logoutChoice != 'Y' &&
                                            logoutChoice != 'n' && logoutChoice != 'N'))
                                    {
                                        cout << "  Invalid input! Please enter y or n: ";
                                        cin >> logoutInput;
                                        logoutChoice = logoutInput[0];
                                    }

                                    if (logoutChoice == 'y' || logoutChoice == 'Y')
                                    {
                                        cartCount = 0;
                                        cashierLoggedIn = false;
                                        cout << "  Bill discarded. Logging out...\n";
                                    }
                                    else
                                    {
                                        cout << "  Logout cancelled. Please complete or void the bill.\n";
                                    }
                                }
                                else
                                {
                                    cashierLoggedIn = false;
                                    cout << "  Cashier logged out successfully.\n";
                                }
                                break;
                            }

                            default:
                            {
                                cout << "  Invalid option! Please select a number from 0 to 8.\n";
                                break;
                            }
                        }
                    }
                }
                break;
            }

            // ==========================================================
            // PORTAL OPTION 2 : ADMIN LOGIN + ADMIN PANEL
            // ==========================================================
            case '2':
            {
                cout << "+----------------------------------------------------------------------+\n";
                cout << "|                      ADMIN LOGIN  -  STORE MANAGEMENT                |\n";
                cout << "+----------------------------------------------------------------------+\n";

                bool adminGranted = false;
                int adminAttempts = 0;

                do
                {
                    cout << "  Enter Admin PIN (" << adminAttempts + 1 << "/3): ";
                    char pinInput[20];
                    cin >> pinInput;

                    int pinLen = 0;
                    while (pinInput[pinLen] != '\0')
                    {
                        pinLen++;
                    }

                    bool pinOk = true;
                    int enteredPin = 0;

                    if (pinLen < 1 || pinLen > 6)
                    {
                        pinOk = false;
                    }
                    if (pinOk)
                    {
                        for (int d = 0; d < pinLen; d++)
                        {
                            if (pinInput[d] < '0' || pinInput[d] > '9')
                            {
                                pinOk = false;
                                break;
                            }
                            enteredPin = enteredPin * 10 + (pinInput[d] - '0');
                        }
                    }

                    if (pinOk && enteredPin == adminPin)
                    {
                        adminGranted = true;
                    }
                    else
                    {
                        adminAttempts++;
                        if (adminAttempts < 3)
                        {
                            cout << "  Access denied! " << 3 - adminAttempts
                                 << " attempt(s) remaining.\n";
                        }
                    }
                } while (!adminGranted && adminAttempts < 3);

                if (!adminGranted)
                {
                    cout << "\n  Admin login failed. Returning to Main Portal...\n";
                }
                else
                {
                    cout << "\n  Login successful. Welcome to the Admin Control Panel!\n";

                    // ---------------- ADMIN PANEL LOOP ----------------
                    bool adminLoggedIn = true;

                    while (adminLoggedIn)
                    {
                        int lowStockCount = 0;
                        for (int i = 0; i < productCount; i++)
                        {
                            if (itemStock[i] <= lowStockLimit)
                            {
                                lowStockCount++;
                            }
                        }
                        int availableCoupons = 0;
                        for (int c = 0; c < couponCount; c++)
                        {
                            if (!couponUsed[c])
                            {
                                availableCoupons++;
                            }
                        }

                        cout << "\n+======================================================================+\n";
                        cout << "|                  SUPER MART  -  ADMIN CONTROL PANEL                  |\n";
                        cout << "|                     Store Management & Analytics                     |\n";
                        cout << "+======================================================================+\n";
                        cout << "  Bills Today : " << receiptCount << "   |   Items Sold : "
                             << totalItemsSold << "   |   Net Revenue : Rs. " << totalRevenue << "\n";
                        cout << "  Products : " << productCount << "   |   Low Stock Alerts : "
                             << lowStockCount << "   |   Coupons Available : " << availableCoupons
                             << "\n";
                        cout << "+----------------------------------------------------------------------+\n";
                        cout << "|  1. Sales Dashboard                5. Coupon Management              |\n";
                        cout << "|  2. Transaction History            6. Search Receipt by Number       |\n";
                        cout << "|  3. Product Sales & Stock Report                                     |\n";
                        cout << "|  4. Inventory Management           0. Logout to Main Portal          |\n";
                        cout << "+======================================================================+\n";
                        cout << "  Select option: ";

                        char adminInput[50];
                        cin >> adminInput;
                        char adminChoice = adminInput[0];
                        if (adminInput[1] != '\0')
                        {
                            adminChoice = '?';
                        }
                        cout << "\n";

                        switch (adminChoice)
                        {
                            // ==========================================
                            // ADMIN 1 : SALES DASHBOARD
                            // ==========================================
                            case '1':
                            {
                                cout << "  ======================== DAILY SALES DASHBOARD ========================\n";

                                if (receiptCount == 0)
                                {
                                    cout << "  No bills have been recorded yet today.\n";
                                }
                                else
                                {
                                    cout << "  Business is running. Here is today's performance:\n";
                                }

                                cout << "  ----------------------------------------------------------------------\n";
                                cout << "  Bills / Customers Served : " << receiptCount << "\n";
                                cout << "  Total Items Sold         : " << totalItemsSold << "\n";
                                cout << "  Gross Sales (Subtotal)   : Rs. " << totalSubtotal << "\n";
                                cout << "  Tax Collected (18%)      : Rs. " << totalTax << "\n";
                                cout << "  Membership Discounts     : Rs. " << totalMemberDisc << "\n";
                                cout << "  Coupon Discounts         : Rs. " << totalCouponDisc << "\n";
                                cout << "  Total Discounts Given    : Rs. "
                                     << totalMemberDisc + totalCouponDisc << "\n";
                                cout << "  ----------------------------------------------------------------------\n";
                                cout << "  NET REVENUE              : Rs. " << totalRevenue << "\n";

                                if (receiptCount > 0)
                                {
                                    cout << "  Average Bill Value       : Rs. "
                                         << totalRevenue / receiptCount << "\n";
                                }
                                else
                                {
                                    cout << "  Average Bill Value       : Rs. 0.00\n";
                                }

                                cout << "  Member Bills             : " << memberBills
                                     << "   |   Coupon Bills : " << couponBills << "\n";
                                cout << "  ----------------------------------------------------------------------\n";
                                cout << "  PAYMENT BREAKDOWN\n";
                                cout << "    Cash          : " << cashBills << " bill(s)  |  Rs. "
                                     << cashRevenue << "\n";
                                cout << "    Card          : " << cardBills << " bill(s)  |  Rs. "
                                     << cardRevenue << "\n";
                                cout << "    Mobile Wallet : " << walletBills << " bill(s)  |  Rs. "
                                     << walletRevenue << "\n";

                                if (totalItemsSold > 0)
                                {
                                    int bestIndex = -1;
                                    int bestQty = 0;
                                    for (int i = 0; i < productCount; i++)
                                    {
                                        if (productQtySold[i] > bestQty)
                                        {
                                            bestQty = productQtySold[i];
                                            bestIndex = i;
                                        }
                                    }
                                    if (bestIndex != -1)
                                    {
                                        cout << "  ----------------------------------------------------------------------\n";
                                        cout << "  BEST SELLER              : " << itemName[bestIndex]
                                             << " (" << bestQty << " units sold)\n";
                                    }
                                }
                                cout << "  ======================================================================\n";
                                break;
                            }

                            // ==========================================
                            // ADMIN 2 : TRANSACTION HISTORY
                            // ==========================================
                            case '2':
                            {
                                cout << "  ========================= TRANSACTION HISTORY =========================\n";

                                if (receiptCount == 0)
                                {
                                    cout << "  No sales have been recorded yet today.\n";
                                }
                                else
                                {
                                    for (int r = 0; r < receiptCount; r++)
                                    {
                                        cout << "  ----------------------------------------------------------------------\n";
                                        cout << "  RECEIPT #" << 1001 + r << "                                      Payment : ";
                                        if (salePayment[r] == '1')
                                        {
                                            cout << "Cash\n";
                                        }
                                        else if (salePayment[r] == '2')
                                        {
                                            cout << "Card\n";
                                        }
                                        else
                                        {
                                            cout << "Mobile Wallet\n";
                                        }

                                        cout << "  Items Sold : " << saleItems[r] << "   |   Member : ";
                                        if (saleWasMember[r])
                                        {
                                            cout << "Yes\n";
                                        }
                                        else
                                        {
                                            cout << "No\n";
                                        }

                                        cout << "  Subtotal   : Rs. " << saleSubtotal[r] << "\n";
                                        cout << "  Tax (18%)  : Rs. " << saleTax[r] << "\n";
                                        cout << "  Member Disc: Rs. " << saleMemberDisc[r] << "\n";
                                        cout << "  Coupon     : ";
                                        if (saleCouponCode[r] != 0)
                                        {
                                            cout << saleCouponCode[r] << " (" << saleCouponPct[r]
                                                 << "%)  -Rs. " << saleCouponDisc[r] << "\n";
                                        }
                                        else
                                        {
                                            cout << "None\n";
                                        }

                                        cout << "  TOTAL PAID : Rs. " << saleTotal[r] << "\n";
                                        if (salePayment[r] == '1')
                                        {
                                            cout << "  Cash Given : Rs. " << saleCashGiven[r]
                                                 << "   |   Change : Rs. " << saleChange[r] << "\n";
                                        }
                                    }
                                    cout << "  ----------------------------------------------------------------------\n";
                                }
                                break;
                            }

                            // ==========================================
                            // ADMIN 3 : PRODUCT SALES & STOCK REPORT
                            // ==========================================
                            case '3':
                            {
                                cout << "  ==================== PRODUCT SALES & STOCK REPORT =====================\n";
                                cout << "  #   ITEM                      PRICE   STOCK    SOLD          SALES\n";
                                cout << "  ---  ----------------  -------------  ------  ------  -------------\n";

                                for (int i = 0; i < productCount; i++)
                                {
                                    int nameLen = 0;
                                    while (itemName[i][nameLen] != '\0')
                                    {
                                        nameLen++;
                                    }

                                    int whole = (int)itemPrice[i];
                                    int wholeDigits = 0;
                                    if (whole == 0)
                                    {
                                        wholeDigits = 1;
                                    }
                                    while (whole > 0)
                                    {
                                        wholeDigits++;
                                        whole = whole / 10;
                                    }
                                    int priceLen = wholeDigits + 7;

                                    int stockVal = itemStock[i];
                                    int stockDigits = 0;
                                    if (stockVal == 0)
                                    {
                                        stockDigits = 1;
                                    }
                                    while (stockVal > 0)
                                    {
                                        stockDigits++;
                                        stockVal = stockVal / 10;
                                    }

                                    int soldVal = productQtySold[i];
                                    int soldDigits = 0;
                                    if (soldVal == 0)
                                    {
                                        soldDigits = 1;
                                    }
                                    while (soldVal > 0)
                                    {
                                        soldDigits++;
                                        soldVal = soldVal / 10;
                                    }

                                    int wholeSales = (int)productSales[i];
                                    int salesDigits = 0;
                                    if (wholeSales == 0)
                                    {
                                        salesDigits = 1;
                                    }
                                    while (wholeSales > 0)
                                    {
                                        salesDigits++;
                                        wholeSales = wholeSales / 10;
                                    }
                                    int salesLen = salesDigits + 7;

                                    cout << "  ";
                                    if (i + 1 < 10)
                                    {
                                        cout << "0";
                                    }
                                    cout << i + 1 << "  " << itemName[i];
                                    for (int sp = nameLen; sp < 16; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << "  ";
                                    for (int sp = priceLen; sp < 13; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << "Rs. " << itemPrice[i] << "  ";
                                    for (int sp = stockDigits; sp < 6; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << itemStock[i] << "  ";
                                    for (int sp = soldDigits; sp < 6; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << productQtySold[i] << "  ";
                                    for (int sp = salesLen; sp < 13; sp++)
                                    {
                                        cout << ' ';
                                    }
                                    cout << "Rs. " << productSales[i];

                                    if (itemStock[i] == 0)
                                    {
                                        cout << "  [OUT OF STOCK]";
                                    }
                                    else if (itemStock[i] <= lowStockLimit)
                                    {
                                        cout << "  [LOW]";
                                    }
                                    cout << "\n";
                                }

                                cout << "  ---  ----------------  -------------  ------  ------  -------------\n";
                                cout << "  Total Units Sold : " << totalItemsSold
                                     << "   |   Total Item Sales : Rs. " << totalSubtotal << "\n";
                                break;
                            }

                            // ==========================================
                            // ADMIN 4 : INVENTORY MANAGEMENT
                            // ==========================================
                            case '4':
                            {
                                bool inventoryRunning = true;

                                while (inventoryRunning)
                                {
                                    cout << "  ------------------------- INVENTORY MANAGEMENT ------------------------\n";
                                    cout << "  #   ITEM                      PRICE  STOCK\n";
                                    cout << "  --  ----------------  -------------  ----------\n";

                                    for (int i = 0; i < productCount; i++)
                                    {
                                        int nameLen = 0;
                                        while (itemName[i][nameLen] != '\0')
                                        {
                                            nameLen++;
                                        }
                                        int whole = (int)itemPrice[i];
                                        int wholeDigits = 0;
                                        if (whole == 0)
                                        {
                                            wholeDigits = 1;
                                        }
                                        while (whole > 0)
                                        {
                                            wholeDigits++;
                                            whole = whole / 10;
                                        }
                                        int priceLen = wholeDigits + 7;

                                        cout << "  ";
                                        if (i + 1 < 10)
                                        {
                                            cout << "0";
                                        }
                                        cout << i + 1 << "  " << itemName[i];
                                        for (int sp = nameLen; sp < 16; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "  ";
                                        for (int sp = priceLen; sp < 13; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << itemPrice[i] << "  "
                                             << itemStock[i] << " units";
                                        if (itemStock[i] == 0)
                                        {
                                            cout << "   [OUT OF STOCK]";
                                        }
                                        else if (itemStock[i] <= lowStockLimit)
                                        {
                                            cout << "   [LOW STOCK]";
                                        }
                                        cout << "\n";
                                    }

                                    cout << "  ----------------------------------------------------------------------\n";
                                    cout << "    1. Restock Existing Product\n";
                                    cout << "    2. Add New Product\n";
                                    cout << "    0. Back to Admin Panel\n";
                                    cout << "  Select option: ";

                                    char invInput[50];
                                    cin >> invInput;
                                    char invChoice = invInput[0];
                                    if (invInput[1] != '\0')
                                    {
                                        invChoice = '?';
                                    }
                                    cout << "\n";

                                    switch (invChoice)
                                    {
                                        // -------- INVENTORY 1 : RESTOCK --------
                                        case '1':
                                        {
                                            char restockName[50];
                                            cout << "  Enter product name to restock (or 0 to cancel): ";
                                            cin >> restockName;

                                            if (restockName[0] == '0' && restockName[1] == '\0')
                                            {
                                                cout << "  Restock cancelled.\n";
                                            }
                                            else
                                            {
                                                int found = -1;
                                                for (int p = 0; p < productCount && found == -1; p++)
                                                {
                                                    bool same = true;
                                                    int k = 0;
                                                    while (same &&
                                                           (itemName[p][k] != '\0' ||
                                                            restockName[k] != '\0'))
                                                    {
                                                        char a = itemName[p][k];
                                                        char b = restockName[k];
                                                        if (a >= 'A' && a <= 'Z')
                                                        {
                                                            a = a - 'A' + 'a';
                                                        }
                                                        if (b >= 'A' && b <= 'Z')
                                                        {
                                                            b = b - 'A' + 'a';
                                                        }
                                                        if (a != b)
                                                        {
                                                            same = false;
                                                        }
                                                        k++;
                                                    }
                                                    if (same)
                                                    {
                                                        found = p;
                                                    }
                                                }

                                                if (found == -1)
                                                {
                                                    cout << "  Product not found in the catalogue.\n";
                                                }
                                                else
                                                {
                                                    char addQtyInput[20];
                                                    int addQty = 0;
                                                    bool qtyIsNumber = true;
                                                    int qtyLen = 0;

                                                    cout << "  Current stock of " << itemName[found]
                                                         << " is " << itemStock[found]
                                                         << ". Units to add (1-5000): ";
                                                    cin >> addQtyInput;

                                                    while (addQtyInput[qtyLen] != '\0')
                                                    {
                                                        qtyLen++;
                                                    }
                                                    if (qtyLen < 1 || qtyLen > 4)
                                                    {
                                                        qtyIsNumber = false;
                                                    }
                                                    if (qtyIsNumber)
                                                    {
                                                        for (int d = 0; d < qtyLen; d++)
                                                        {
                                                            if (addQtyInput[d] < '0' ||
                                                                addQtyInput[d] > '9')
                                                            {
                                                                qtyIsNumber = false;
                                                                break;
                                                            }
                                                            addQty =
                                                                addQty * 10 + (addQtyInput[d] - '0');
                                                        }
                                                    }

                                                    if (!qtyIsNumber || addQty < 1 || addQty > 5000)
                                                    {
                                                        cout << "  Invalid quantity! Enter a whole number "
                                                             << "between 1 and 5000.\n";
                                                    }
                                                    else if (itemStock[found] + addQty > 99999)
                                                    {
                                                        cout << "  Stock limit reached! Maximum stock per "
                                                             << "product is 99999 units.\n";
                                                    }
                                                    else
                                                    {
                                                        cout << "  Restocked " << itemName[found]
                                                             << ": " << itemStock[found] << " -> ";
                                                        itemStock[found] =
                                                            itemStock[found] + addQty;
                                                        cout << itemStock[found] << " units.\n";
                                                    }
                                                }
                                            }
                                            break;
                                        }

                                        // -------- INVENTORY 2 : ADD NEW PRODUCT --------
                                        case '2':
                                        {
                                            if (productCount >= 20)
                                            {
                                                cout << "  Catalogue is full! Maximum 20 products "
                                                     << "are allowed.\n";
                                            }
                                            else
                                            {
                                                char newName[50];
                                                cout << "  New product name (one word, max 15 characters, "
                                                     << "0 to cancel): ";
                                                cin >> newName;

                                                if (newName[0] == '0' && newName[1] == '\0')
                                                {
                                                    cout << "  Add product cancelled.\n";
                                                }
                                                else
                                                {
                                                    int nameLen = 0;
                                                    while (newName[nameLen] != '\0')
                                                    {
                                                        nameLen++;
                                                    }

                                                    if (nameLen < 1 || nameLen > 15)
                                                    {
                                                        cout << "  Invalid name! Use 1 to 15 characters "
                                                             << "with no spaces.\n";
                                                    }
                                                    else
                                                    {
                                                        // Check for duplicate product name
                                                        int duplicate = -1;
                                                        for (int p = 0;
                                                             p < productCount && duplicate == -1;
                                                             p++)
                                                        {
                                                            bool same = true;
                                                            int k = 0;
                                                            while (same &&
                                                                   (itemName[p][k] != '\0' ||
                                                                    newName[k] != '\0'))
                                                            {
                                                                char a = itemName[p][k];
                                                                char b = newName[k];
                                                                if (a >= 'A' && a <= 'Z')
                                                                {
                                                                    a = a - 'A' + 'a';
                                                                }
                                                                if (b >= 'A' && b <= 'Z')
                                                                {
                                                                    b = b - 'A' + 'a';
                                                                }
                                                                if (a != b)
                                                                {
                                                                    same = false;
                                                                }
                                                                k++;
                                                            }
                                                            if (same)
                                                            {
                                                                duplicate = p;
                                                            }
                                                        }

                                                        if (duplicate != -1)
                                                        {
                                                            cout << "  A product named "
                                                                 << itemName[duplicate]
                                                                 << " already exists in the catalogue.\n";
                                                        }
                                                        else
                                                        {
                                                            char priceInput[50];
                                                            cout << "  Price per unit in Rs. (e.g. 250 or 99.50): ";
                                                            cin >> priceInput;

                                                            int pLen = 0;
                                                            while (priceInput[pLen] != '\0')
                                                            {
                                                                pLen++;
                                                            }

                                                            bool priceOk = true;
                                                            if (pLen < 1 || pLen > 10)
                                                            {
                                                                priceOk = false;
                                                            }

                                                            bool seenDot = false;
                                                            int fracCount = 0;
                                                            int digitCount = 0;
                                                            double wholePart = 0.0;
                                                            double fracPart = 0.0;
                                                            double place = 0.1;

                                                            for (int d = 0; d < pLen; d++)
                                                            {
                                                                char ch = priceInput[d];
                                                                if (ch >= '0' && ch <= '9')
                                                                {
                                                                    digitCount++;
                                                                    if (!seenDot)
                                                                    {
                                                                        wholePart =
                                                                            wholePart * 10.0 +
                                                                            (ch - '0');
                                                                    }
                                                                    else
                                                                    {
                                                                        fracPart =
                                                                            fracPart +
                                                                            (ch - '0') * place;
                                                                        place = place / 10.0;
                                                                        fracCount++;
                                                                    }
                                                                }
                                                                else if (ch == '.' && !seenDot)
                                                                {
                                                                    seenDot = true;
                                                                }
                                                                else
                                                                {
                                                                    priceOk = false;
                                                                }
                                                            }

                                                            if (digitCount == 0 || fracCount > 2)
                                                            {
                                                                priceOk = false;
                                                            }
                                                            double newPrice = wholePart + fracPart;
                                                            if (priceOk &&
                                                                (newPrice <= 0.0 ||
                                                                 newPrice > 100000.0))
                                                            {
                                                                priceOk = false;
                                                            }

                                                            if (!priceOk)
                                                            {
                                                                cout << "  Invalid price! Enter a valid amount "
                                                                     << "between 0.01 and 100000.00 with up to "
                                                                     << "2 decimal places.\n";
                                                            }
                                                            else
                                                            {
                                                                char stockInput[20];
                                                                int openStock = 0;
                                                                bool stockOk = true;
                                                                int sLen = 0;

                                                                cout << "  Opening stock in units (0-9999): ";
                                                                cin >> stockInput;

                                                                while (stockInput[sLen] != '\0')
                                                                {
                                                                    sLen++;
                                                                }
                                                                if (sLen < 1 || sLen > 4)
                                                                {
                                                                    stockOk = false;
                                                                }
                                                                if (stockOk)
                                                                {
                                                                    for (int d = 0; d < sLen; d++)
                                                                    {
                                                                        if (stockInput[d] < '0' ||
                                                                            stockInput[d] > '9')
                                                                        {
                                                                            stockOk = false;
                                                                            break;
                                                                        }
                                                                        openStock =
                                                                            openStock * 10 +
                                                                            (stockInput[d] - '0');
                                                                    }
                                                                }

                                                                if (!stockOk ||
                                                                    openStock < 0 ||
                                                                    openStock > 9999)
                                                                {
                                                                    cout << "  Invalid stock! Enter a whole "
                                                                         << "number between 0 and 9999.\n";
                                                                }
                                                                else
                                                                {
                                                                    // Copy the name into the product array
                                                                    for (int chIdx = 0;
                                                                         chIdx <= nameLen;
                                                                         chIdx++)
                                                                    {
                                                                        itemName[productCount]
                                                                                [chIdx] =
                                                                            newName[chIdx];
                                                                    }
                                                                    itemPrice[productCount] = newPrice;
                                                                    itemStock[productCount] =
                                                                        openStock;
                                                                    productQtySold[productCount] = 0;
                                                                    productSales[productCount] = 0.0;
                                                                    productCount++;

                                                                    cout << "  New product added successfully: "
                                                                         << newName << " at Rs. "
                                                                         << newPrice << " with "
                                                                         << openStock
                                                                         << " unit(s) in stock.\n";
                                                                    cout << "  It is now available in the "
                                                                         << "Cashier Panel.\n";
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            break;
                                        }

                                        case '0':
                                        {
                                            inventoryRunning = false;
                                            break;
                                        }

                                        default:
                                        {
                                            cout << "  Invalid option! Please select 0, 1 or 2.\n";
                                            break;
                                        }
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // ADMIN 5 : COUPON MANAGEMENT
                            // ==========================================
                            case '5':
                            {
                                bool couponRunning = true;

                                while (couponRunning)
                                {
                                    cout << "  -------------------------- COUPON MANAGEMENT --------------------------\n";
                                    cout << "  CODE        DISCOUNT     MIN SUBTOTAL  STATUS\n";
                                    cout << "  ------  --------  ----------  ---------------  ----------\n";

                                    for (int c = 0; c < couponCount; c++)
                                    {
                                        int pctVal = couponPercent[c];
                                        int pctDigits = 0;
                                        while (pctVal > 0)
                                        {
                                            pctDigits++;
                                            pctVal = pctVal / 10;
                                        }

                                        int minVal = couponMinBill[c];
                                        int minDigits = 0;
                                        if (minVal == 0)
                                        {
                                            minDigits = 1;
                                        }
                                        while (minVal > 0)
                                        {
                                            minDigits++;
                                            minVal = minVal / 10;
                                        }
                                        // "Rs. " + digits + ".00"
                                        int minLen = 4 + minDigits + 3;

                                        cout << "  " << couponCode[c] << "    ";
                                        for (int sp = pctDigits + 1; sp < 10; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << couponPercent[c] << "%  ";
                                        for (int sp = minLen; sp < 15; sp++)
                                        {
                                            cout << ' ';
                                        }
                                        cout << "Rs. " << couponMinBill[c] << ".00  ";

                                        if (couponUsed[c])
                                        {
                                            cout << "Used\n";
                                        }
                                        else
                                        {
                                            cout << "Available\n";
                                        }
                                    }

                                    cout << "  ----------------------------------------------------------------------\n";
                                    cout << "    1. Create New Coupon\n";
                                    cout << "    0. Back to Admin Panel\n";
                                    cout << "  Select option: ";

                                    char couponMenuInput[50];
                                    cin >> couponMenuInput;
                                    char couponMenuChoice = couponMenuInput[0];
                                    if (couponMenuInput[1] != '\0')
                                    {
                                        couponMenuChoice = '?';
                                    }
                                    cout << "\n";

                                    switch (couponMenuChoice)
                                    {
                                        // -------- COUPON 1 : CREATE NEW COUPON --------
                                        case '1':
                                        {
                                            if (couponCount >= 20)
                                            {
                                                cout << "  Coupon list is full! Maximum 20 coupons "
                                                     << "are allowed.\n";
                                            }
                                            else
                                            {
                                                char newCodeInput[50];
                                                cout << "  New coupon code (exactly 6 digits, 0 to cancel): ";
                                                cin >> newCodeInput;

                                                if (newCodeInput[0] == '0' &&
                                                    newCodeInput[1] == '\0')
                                                {
                                                    cout << "  Coupon creation cancelled.\n";
                                                }
                                                else
                                                {
                                                    int codeLen = 0;
                                                    while (newCodeInput[codeLen] != '\0')
                                                    {
                                                        codeLen++;
                                                    }

                                                    bool codeOk = true;
                                                    if (codeLen != 6)
                                                    {
                                                        codeOk = false;
                                                    }

                                                    int newCode = 0;
                                                    if (codeOk)
                                                    {
                                                        for (int d = 0; d < 6; d++)
                                                        {
                                                            if (newCodeInput[d] < '0' ||
                                                                newCodeInput[d] > '9')
                                                            {
                                                                codeOk = false;
                                                                break;
                                                            }
                                                            newCode =
                                                                newCode * 10 +
                                                                (newCodeInput[d] - '0');
                                                        }
                                                    }

                                                    if (codeOk &&
                                                        (newCode < 100000 || newCode > 999999))
                                                    {
                                                        codeOk = false;
                                                    }

                                                    if (!codeOk)
                                                    {
                                                        cout << "  Invalid coupon code! The code must be "
                                                             << "exactly 6 digits and cannot start with 0.\n";
                                                    }
                                                    else
                                                    {
                                                        int duplicateCode = -1;
                                                        for (int c = 0;
                                                             c < couponCount && duplicateCode == -1;
                                                             c++)
                                                        {
                                                            if (couponCode[c] == newCode)
                                                            {
                                                                duplicateCode = c;
                                                            }
                                                        }

                                                        if (duplicateCode != -1)
                                                        {
                                                            cout << "  Coupon code " << newCode
                                                                 << " already exists.\n";
                                                        }
                                                        else
                                                        {
                                                            char pctInput[20];
                                                            int newPct = 0;
                                                            bool pctOk = true;
                                                            int pLen = 0;

                                                            cout << "  Discount percentage (1-50): ";
                                                            cin >> pctInput;

                                                            while (pctInput[pLen] != '\0')
                                                            {
                                                                pLen++;
                                                            }
                                                            if (pLen < 1 || pLen > 2)
                                                            {
                                                                pctOk = false;
                                                            }
                                                            if (pctOk)
                                                            {
                                                                for (int d = 0; d < pLen; d++)
                                                                {
                                                                    if (pctInput[d] < '0' ||
                                                                        pctInput[d] > '9')
                                                                    {
                                                                        pctOk = false;
                                                                        break;
                                                                    }
                                                                    newPct =
                                                                        newPct * 10 +
                                                                        (pctInput[d] - '0');
                                                                }
                                                            }

                                                            if (!pctOk || newPct < 1 || newPct > 50)
                                                            {
                                                                cout << "  Invalid discount! Enter a whole "
                                                                     << "number between 1 and 50.\n";
                                                            }
                                                            else
                                                            {
                                                                char minInput[20];
                                                                int newMin = 0;
                                                                bool minOk = true;
                                                                int mLen = 0;

                                                                cout << "  Minimum subtotal in Rs. "
                                                                     << "(0-1000000): ";
                                                                cin >> minInput;

                                                                while (minInput[mLen] != '\0')
                                                                {
                                                                    mLen++;
                                                                }
                                                                if (mLen < 1 || mLen > 7)
                                                                {
                                                                    minOk = false;
                                                                }
                                                                if (minOk)
                                                                {
                                                                    for (int d = 0; d < mLen; d++)
                                                                    {
                                                                        if (minInput[d] < '0' ||
                                                                            minInput[d] > '9')
                                                                        {
                                                                            minOk = false;
                                                                            break;
                                                                        }
                                                                        newMin =
                                                                            newMin * 10 +
                                                                            (minInput[d] - '0');
                                                                    }
                                                                }

                                                                if (!minOk || newMin < 0 ||
                                                                    newMin > 1000000)
                                                                {
                                                                    cout << "  Invalid minimum subtotal! "
                                                                         << "Enter a whole number between 0 and "
                                                                         << "1000000.\n";
                                                                }
                                                                else
                                                                {
                                                                    couponCode[couponCount] = newCode;
                                                                    couponPercent[couponCount] =
                                                                        newPct;
                                                                    couponMinBill[couponCount] =
                                                                        newMin;
                                                                    couponUsed[couponCount] = false;
                                                                    couponCount++;

                                                                    cout << "  Coupon created successfully!\n";
                                                                    cout << "  Code: " << newCode
                                                                         << " | Discount: " << newPct
                                                                         << "% | Min Subtotal: Rs. "
                                                                         << (double)newMin
                                                                         << " | Single-use\n";
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                            break;
                                        }

                                        case '0':
                                        {
                                            couponRunning = false;
                                            break;
                                        }

                                        default:
                                        {
                                            cout << "  Invalid option! Please select 0 or 1.\n";
                                            break;
                                        }
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // ADMIN 6 : SEARCH RECEIPT BY NUMBER
                            // ==========================================
                            case '6':
                            {
                                cout << "  =========================== SEARCH RECEIPT ============================\n";

                                if (receiptCount == 0)
                                {
                                    cout << "  No sales have been recorded yet today.\n";
                                }
                                else
                                {
                                    cout << "  Valid receipt numbers are 1001 to "
                                         << 1000 + receiptCount << ".\n";
                                    cout << "  Enter receipt number (0 to cancel): ";

                                    char searchInput[50];
                                    cin >> searchInput;

                                    bool searchOk = true;
                                    int searchLen = 0;
                                    while (searchInput[searchLen] != '\0')
                                    {
                                        searchLen++;
                                    }
                                    if (searchLen < 1 || searchLen > 6)
                                    {
                                        searchOk = false;
                                    }

                                    int searchNo = 0;
                                    if (searchOk)
                                    {
                                        for (int d = 0; d < searchLen; d++)
                                        {
                                            if (searchInput[d] < '0' ||
                                                searchInput[d] > '9')
                                            {
                                                searchOk = false;
                                                break;
                                            }
                                            searchNo =
                                                searchNo * 10 + (searchInput[d] - '0');
                                        }
                                    }

                                    if (!searchOk)
                                    {
                                        cout << "  Invalid receipt number! Enter digits only.\n";
                                    }
                                    else if (searchNo == 0)
                                    {
                                        cout << "  Receipt search cancelled.\n";
                                    }
                                    else if (searchNo < 1001 ||
                                             searchNo > 1000 + receiptCount)
                                    {
                                        cout << "  Receipt #" << searchNo
                                             << " was not found in today's records.\n";
                                    }
                                    else
                                    {
                                        int r = searchNo - 1001;

                                        cout << "  ----------------------------------------------------------------------\n";
                                        cout << "  RECEIPT #" << 1001 + r << "                                      Payment : ";
                                        if (salePayment[r] == '1')
                                        {
                                            cout << "Cash\n";
                                        }
                                        else if (salePayment[r] == '2')
                                        {
                                            cout << "Card\n";
                                        }
                                        else
                                        {
                                            cout << "Mobile Wallet\n";
                                        }

                                        cout << "  Items Sold : " << saleItems[r] << "   |   Member : ";
                                        if (saleWasMember[r])
                                        {
                                            cout << "Yes\n";
                                        }
                                        else
                                        {
                                            cout << "No\n";
                                        }

                                        cout << "  Subtotal   : Rs. " << saleSubtotal[r] << "\n";
                                        cout << "  Tax (18%)  : Rs. " << saleTax[r] << "\n";
                                        cout << "  Member Disc: Rs. " << saleMemberDisc[r] << "\n";
                                        cout << "  Coupon     : ";
                                        if (saleCouponCode[r] != 0)
                                        {
                                            cout << saleCouponCode[r] << " (" << saleCouponPct[r]
                                                 << "%)  -Rs. " << saleCouponDisc[r] << "\n";
                                        }
                                        else
                                        {
                                            cout << "None\n";
                                        }

                                        cout << "  TOTAL PAID : Rs. " << saleTotal[r] << "\n";
                                        if (salePayment[r] == '1')
                                        {
                                            cout << "  Cash Given : Rs. " << saleCashGiven[r]
                                                 << "   |   Change : Rs. " << saleChange[r] << "\n";
                                        }
                                        cout << "  ----------------------------------------------------------------------\n";
                                    }
                                }
                                break;
                            }

                            // ==========================================
                            // ADMIN 0 : LOGOUT
                            // ==========================================
                            case '0':
                            {
                                adminLoggedIn = false;
                                cout << "  Admin logged out successfully.\n";
                                break;
                            }

                            default:
                            {
                                cout << "  Invalid option! Please select a number from 0 to 6.\n";
                                break;
                            }
                        }
                    }
                }
                break;
            }

            // ==========================================================
            // PORTAL OPTION 0 : EXIT SYSTEM
            // ==========================================================
            case '0':
            {
                systemRunning = false;
                cout << "+======================================================================+\n";
                cout << "|                                                                      |\n";
                cout << "|         Thank you for using SUPER MART Smart Billing System!         |\n";
                cout << "|                    Have a wonderful day ahead.                       |\n";
                cout << "|                                                                      |\n";
                cout << "+======================================================================+\n";
                break;
            }

            default:
            {
                cout << "  Invalid choice! Please enter 1 for Cashier, 2 for Admin or 0 to Exit.\n";
                break;
            }
        }
    }

    return 0;
}
