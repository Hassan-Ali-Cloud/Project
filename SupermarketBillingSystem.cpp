/*
================================================================================
  PROJECT      : Supermarket Billing System
  COURSE       : Introduction to Computing - Lab Project (Fall 2026, A-7)
  INSTRUCTOR   : Maria Faizi
  GROUP NO.    : 4

  GROUP MEMBERS:
    1. Dawer Imran   (L1F26BSCS0281) - Project Lead
    2. Hussain Ali   (L1F26BSCS0296) - System Designer
    3. Hassan Ali    (L1F26BSCS0297) - Programmer
    4. Riyan Ahmed   (L1F26BSCS0310) - Tester

  DESCRIPTION:
    A complete console-based supermarket billing system. The cashier enters
    item names (not prices); the program matches them with a pre-stored
    catalog, builds a cart, calculates 18% sales tax and applies membership
    and coupon discounts. It prints a formatted receipt, updates stock and
    records every sale for the Admin Panel. The admin can view the daily
    sales report, sales summary, complete bills, inventory and coupons.

  CONSTRAINTS FOLLOWED:
    - Single source file
    - Only <iostream> is included (no string, cstring, iomanip, fstream, etc.)
    - Uses only arrays, loops, if-else, switch, cout, cin and basic datatypes
    - All text handling (length, copy, compare, trim, search) is written by us

  DEMO LOGIN:
    Admin Panel -> Username: admin | Password: admin123

  DEMO COUPONS (each can be used once per session):
    SAVE10    - 10% off, no minimum bill
    SAVE20    - 20% off, minimum bill Rs. 3,000 (before discounts)
    MEGA25    - 25% off, minimum bill Rs. 6,000 (before discounts)
    FLAT500   - Rs. 500 off, minimum bill Rs. 2,500 (before discounts)
    FLAT1000  - Rs. 1,000 off, minimum bill Rs. 5,000 (before discounts)
    EID15     - 15% off, minimum bill Rs. 1,500 (before discounts)

  BILLING RULES:
    1. Subtotal = sum of (unit price x quantity) for all cart items
    2. Sales Tax = 18% of Subtotal
    3. Bill before Discounts = Subtotal + Sales Tax
    4. Membership Discount = 15% of Bill before Discounts (if customer is a member)
    5. Coupon Discount = percentage or flat amount, calculated on the amount
       remaining after membership discount (flat discount is capped at that amount)
    6. Total Payable = Bill before Discounts - Membership Discount - Coupon Discount

  NOTE:
    Because only <iostream> is allowed, data is stored in arrays and lives in
    memory for the current session (it resets when the program is closed).
================================================================================
*/

#include <iostream>
using namespace std;

/* ============================================================================
   SECTION 1 : CONSTANTS
   ============================================================================ */

const int MAX_PRODUCTS      = 40;    // maximum products in catalog
const int MAX_CART_ITEMS    = 30;    // maximum different items in one cart
const int MAX_COUPONS       = 14;    // maximum coupons in database
const int MAX_TRANSACTIONS  = 500;   // maximum bills stored in daily sales log

const int NAME_LEN          = 32;    // product name size (max 31 characters)
const int PERSON_LEN        = 40;    // cashier / customer name size
const int CODE_LEN          = 16;    // coupon code size (max 15 characters)
const int INPUT_LEN         = 100;   // general input buffer size

const double TAX_RATE       = 0.18;  // 18% sales tax
const double MEMBER_RATE    = 0.15;  // 15% membership discount

const char ADMIN_USER[]     = "admin";
const char ADMIN_PASS[]     = "admin123";

const char STORE_NAME[]     = "SMARTMART SUPERSTORE";
const char STORE_ADDRESS[]  = "123 Main Boulevard, Gulberg, Lahore";
const char STORE_PHONE[]    = "Tel: 042-1234567";

/* ============================================================================
   SECTION 2 : GLOBAL ARRAYS (ALL DATA OF THE SYSTEM)
   ============================================================================ */

/* ---------- Product catalog (parallel arrays) ---------- */
int    productCount = 0;
char   productName[MAX_PRODUCTS][NAME_LEN];
double productPrice[MAX_PRODUCTS];
int    productStock[MAX_PRODUCTS];

/* ---------- Current shopping cart ---------- */
int cartCount = 0;
int cartProductId[MAX_CART_ITEMS];   // which product is in each cart line
int cartQty[MAX_CART_ITEMS];         // quantity of that product

/* ---------- Coupon database ---------- */
int    couponCount = 0;
char   couponCode[MAX_COUPONS][CODE_LEN];
int    couponType[MAX_COUPONS];      // 1 = percentage, 2 = flat amount
double couponValue[MAX_COUPONS];
double couponMinBill[MAX_COUPONS];
bool   couponActive[MAX_COUPONS];
bool   couponUsed[MAX_COUPONS];

/* ---------- Daily sales log (one row per bill) ---------- */
int    transactionCount = 0;
char   transCashier[MAX_TRANSACTIONS][PERSON_LEN];
char   transCustomer[MAX_TRANSACTIONS][PERSON_LEN];
double transSubtotal[MAX_TRANSACTIONS];
double transTax[MAX_TRANSACTIONS];
double transBeforeDiscount[MAX_TRANSACTIONS];
bool   transMember[MAX_TRANSACTIONS];
double transMemberDiscount[MAX_TRANSACTIONS];
char   transCouponCode[MAX_TRANSACTIONS][CODE_LEN];   // "NONE" if no coupon
double transCouponDiscount[MAX_TRANSACTIONS];
double transTotal[MAX_TRANSACTIONS];
int    transPayment[MAX_TRANSACTIONS];                // 1 = Cash, 2 = Card
double transTendered[MAX_TRANSACTIONS];
double transChange[MAX_TRANSACTIONS];

int    transItemCount[MAX_TRANSACTIONS];
int    transItemId[MAX_TRANSACTIONS][MAX_CART_ITEMS];
int    transItemQty[MAX_TRANSACTIONS][MAX_CART_ITEMS];
double transItemPrice[MAX_TRANSACTIONS][MAX_CART_ITEMS];
double transItemTotal[MAX_TRANSACTIONS][MAX_CART_ITEMS];

/* ---------- Input status flag (becomes true if input stream ends) ---------- */
bool g_inputEnded = false;

/* ============================================================================
   SECTION 3 : OUR OWN TEXT / INPUT HELPERS (NO <string> OR <cstring> USED)
   ============================================================================ */

int textLength(const char text[])
{
    int len = 0;
    while (text[len] != '\0')
    {
        len++;
    }
    return len;
}

char toLowerChar(char c)
{
    if (c >= 'A' && c <= 'Z')
    {
        return (char)(c + 32);
    }
    return c;
}

char toUpperChar(char c)
{
    if (c >= 'a' && c <= 'z')
    {
        return (char)(c - 32);
    }
    return c;
}

bool isSpaceChar(char c)
{
    return (c == ' ' || c == '\t' || c == '\r' || c == '\n');
}

bool isDigitChar(char c)
{
    return (c >= '0' && c <= '9');
}

bool isAlphaChar(char c)
{
    return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'));
}

bool isAlphaNumericChar(char c)
{
    return (isAlphaChar(c) || isDigitChar(c));
}

void copyText(char dest[], int destSize, const char src[])
{
    int i = 0;
    if (destSize <= 0)
    {
        return;
    }
    while (i < destSize - 1 && src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void trimText(char text[])
{
    int len = textLength(text);
    int start = 0;
    int end = len - 1;

    while (start < len && isSpaceChar(text[start]))
    {
        start++;
    }
    while (end >= start && isSpaceChar(text[end]))
    {
        end--;
    }

    int pos = 0;
    for (int i = start; i <= end; i++)
    {
        text[pos] = text[i];
        pos++;
    }
    text[pos] = '\0';
}

void toUpperText(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        text[i] = toUpperChar(text[i]);
    }
}

bool equalText(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
        {
            return false;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

bool equalIgnoreCase(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (toLowerChar(a[i]) != toLowerChar(b[i]))
        {
            return false;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

/* Returns true if 'term' appears anywhere inside 'text' (case-insensitive) */
bool containsIgnoreCase(const char text[], const char term[])
{
    int textLen = textLength(text);
    int termLen = textLength(term);

    if (termLen == 0)
    {
        return true;
    }
    if (termLen > textLen)
    {
        return false;
    }

    for (int i = 0; i <= textLen - termLen; i++)
    {
        bool matched = true;
        for (int j = 0; j < termLen; j++)
        {
            if (toLowerChar(text[i + j]) != toLowerChar(term[j]))
            {
                matched = false;
                break;
            }
        }
        if (matched)
        {
            return true;
        }
    }
    return false;
}

bool isAlphaNumericText(const char text[])
{
    int len = textLength(text);
    if (len == 0)
    {
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isAlphaNumericChar(text[i]))
        {
            return false;
        }
    }
    return true;
}

/* Converts non-negative whole number text to int. Returns -1 if invalid. */
int parseNonNegativeInt(const char text[])
{
    int i = 0;
    while (isSpaceChar(text[i]))
    {
        i++;
    }
    if (!isDigitChar(text[i]))
    {
        return -1;
    }

    long long value = 0;
    while (isDigitChar(text[i]))
    {
        value = value * 10 + (text[i] - '0');
        if (value > 10000000LL)
        {
            return -1;
        }
        i++;
    }

    while (isSpaceChar(text[i]))
    {
        i++;
    }
    if (text[i] != '\0')
    {
        return -1;
    }
    return (int)value;
}

/* Converts non-negative decimal text to double. Returns -1.0 if invalid. */
double parseNonNegativeAmount(const char text[])
{
    int i = 0;
    while (isSpaceChar(text[i]))
    {
        i++;
    }
    if (text[i] == '\0')
    {
        return -1.0;
    }

    double value = 0.0;
    int digits = 0;

    while (isDigitChar(text[i]))
    {
        value = value * 10.0 + (text[i] - '0');
        if (value > 10000000.0)
        {
            return -1.0;
        }
        digits++;
        i++;
    }

    if (text[i] == '.')
    {
        i++;
        double place = 0.1;
        while (isDigitChar(text[i]))
        {
            value = value + (text[i] - '0') * place;
            place = place / 10.0;
            digits++;
            i++;
        }
    }

    if (value > 10000000.0)
    {
        return -1.0;
    }

    while (isSpaceChar(text[i]))
    {
        i++;
    }
    if (text[i] != '\0' || digits == 0)
    {
        return -1.0;
    }
    return value;
}

/* Reads one complete line safely. Sets g_inputEnded if stream is finished. */
bool readLine(char buffer[], int size)
{
    buffer[0] = '\0';
    if (g_inputEnded)
    {
        return false;
    }

    if (!cin.getline(buffer, size))
    {
        if (cin.eof())
        {
            g_inputEnded = true;
            cin.clear();
            buffer[0] = '\0';
            return false;
        }
        /* Line was longer than the buffer: clear error and discard rest */
        cin.clear();
        cin.ignore(10000, '\n');
        buffer[0] = '\0';
        return false;
    }
    return true;
}

/* Reads a line of text (retries if the line is too long). */
bool readText(const char prompt[], char buffer[], int size)
{
    while (!g_inputEnded)
    {
        cout << prompt;
        if (readLine(buffer, size))
        {
            return true;
        }
        if (g_inputEnded)
        {
            buffer[0] = '\0';
            return false;
        }
        cout << "  [!] Input is too long. Please try again.\n";
    }
    buffer[0] = '\0';
    return false;
}

/* Reads a non-negative whole number; repeats until valid. */
int readInt(const char prompt[])
{
    char buffer[INPUT_LEN];
    while (!g_inputEnded)
    {
        cout << prompt;
        if (!readLine(buffer, INPUT_LEN))
        {
            if (g_inputEnded)
            {
                return 0;
            }
            cout << "  [!] Input is too long. Please try again.\n";
            continue;
        }
        int value = parseNonNegativeInt(buffer);
        if (value >= 0)
        {
            return value;
        }
        cout << "  [!] Invalid input. Please enter a whole number (0 or more).\n";
    }
    return 0;
}

/* Reads a non-negative amount (e.g. 1500 or 1500.50); repeats until valid. */
double readAmountInput(const char prompt[])
{
    char buffer[INPUT_LEN];
    while (!g_inputEnded)
    {
        cout << prompt;
        if (!readLine(buffer, INPUT_LEN))
        {
            if (g_inputEnded)
            {
                return 0.0;
            }
            cout << "  [!] Input is too long. Please try again.\n";
            continue;
        }
        double value = parseNonNegativeAmount(buffer);
        if (value >= 0.0)
        {
            return value;
        }
        cout << "  [!] Invalid amount. Enter a number like 1500 or 1500.50.\n";
    }
    return 0.0;
}

/* Asks a yes/no question; repeats until the answer starts with y or n. */
bool askYesNo(const char prompt[])
{
    char buffer[INPUT_LEN];
    while (!g_inputEnded)
    {
        cout << prompt;
        if (!readLine(buffer, INPUT_LEN))
        {
            if (g_inputEnded)
            {
                return false;
            }
            cout << "  [!] Input is too long. Please try again.\n";
            continue;
        }
        trimText(buffer);
        if (buffer[0] == 'y' || buffer[0] == 'Y')
        {
            return true;
        }
        if (buffer[0] == 'n' || buffer[0] == 'N')
        {
            return false;
        }
        cout << "  [!] Please answer y (yes) or n (no).\n";
    }
    return false;
}

/* ============================================================================
   SECTION 4 : NUMBER FORMATTING AND ALIGNMENT HELPERS (NO <iomanip> USED)
   ============================================================================ */

int appendCharToText(char dest[], int pos, char c)
{
    dest[pos] = c;
    dest[pos + 1] = '\0';
    return pos + 1;
}

int appendText(char dest[], int pos, const char src[])
{
    for (int i = 0; src[i] != '\0'; i++)
    {
        dest[pos] = src[i];
        pos++;
    }
    dest[pos] = '\0';
    return pos;
}

/* Converts a non-negative int to text. */
void intToText(int value, char out[])
{
    char temp[16];
    int len = 0;

    if (value <= 0)
    {
        out[0] = '0';
        out[1] = '\0';
        return;
    }

    unsigned int number = (unsigned int)value;
    while (number > 0)
    {
        temp[len] = (char)('0' + (number % 10));
        len++;
        number = number / 10;
    }
    for (int i = 0; i < len; i++)
    {
        out[i] = temp[len - 1 - i];
    }
    out[len] = '\0';
}

/* Rounds a value to 2 decimal places (money rounding). */
double roundTo2(double value)
{
    if (value >= 0.0)
    {
        return (double)((long long)(value * 100.0 + 0.5)) / 100.0;
    }
    return (double)((long long)(value * 100.0 - 0.5)) / 100.0;
}

/* Formats a number with thousands separators and 2 decimals: 1,234.50 */
void formatNumber(double amount, char out[])
{
    bool negative = false;
    if (amount < 0.0)
    {
        negative = true;
        amount = -amount;
    }

    long long cents = (long long)(amount * 100.0 + 0.5);
    long long whole = cents / 100;
    int fraction = (int)(cents % 100);

    char digits[24];
    int len = 0;
    if (whole == 0)
    {
        digits[len] = '0';
        len++;
    }
    else
    {
        while (whole > 0)
        {
            digits[len] = (char)('0' + (whole % 10));
            len++;
            whole = whole / 10;
        }
    }

    int pos = 0;
    if (negative && cents > 0)
    {
        out[pos] = '-';
        pos++;
    }

    for (int i = len - 1; i >= 0; i--)
    {
        out[pos] = digits[i];
        pos++;
        if (i > 0 && i % 3 == 0)
        {
            out[pos] = ',';
            pos++;
        }
    }

    out[pos] = '.';
    out[pos + 1] = (char)('0' + (fraction / 10));
    out[pos + 2] = (char)('0' + (fraction % 10));
    out[pos + 3] = '\0';
}

/* Formats money with currency: "Rs. 1,234.50" or "-Rs. 500.00" */
void formatMoney(double amount, char out[])
{
    int pos = 0;
    if (amount < 0.0)
    {
        pos = appendCharToText(out, pos, '-');
        amount = -amount;
    }
    pos = appendText(out, pos, "Rs. ");
    char number[40];
    formatNumber(amount, number);
    appendText(out, pos, number);
}

/* Formats a number with commas but without unnecessary trailing zeros: 1,000 */
void formatPlainNumber(double value, char out[])
{
    if (value < 0.0)
    {
        value = -value;
    }

    char temp[48];
    formatNumber(value, temp);

    int len = textLength(temp);
    while (len > 0 && temp[len - 1] == '0')
    {
        len--;
    }
    if (len > 0 && temp[len - 1] == '.')
    {
        len--;
    }

    for (int i = 0; i < len; i++)
    {
        out[i] = temp[i];
    }
    out[len] = '\0';
}

void printSpaces(int count)
{
    for (int i = 0; i < count; i++)
    {
        cout << ' ';
    }
}

/* Prints text and pads with spaces on the right to reach 'width'. */
void printLeft(const char text[], int width)
{
    cout << text;
    for (int i = textLength(text); i < width; i++)
    {
        cout << ' ';
    }
}

/* Like printLeft, but cuts text that is longer than 'width'. */
void printLimitedLeft(const char text[], int width)
{
    int len = textLength(text);
    int limit = len;
    if (limit > width)
    {
        limit = width;
    }
    for (int i = 0; i < limit; i++)
    {
        cout << text[i];
    }
    for (int i = limit; i < width; i++)
    {
        cout << ' ';
    }
}

/* Prints text padded with spaces on the left to reach 'width'. */
void printRight(const char text[], int width)
{
    for (int i = textLength(text); i < width; i++)
    {
        cout << ' ';
    }
    cout << text;
}

void printCentered(const char text[], int width)
{
    int spaces = (width - textLength(text)) / 2;
    if (spaces > 0)
    {
        printSpaces(spaces);
    }
    cout << text << "\n";
}

void printMoney(double amount)
{
    char buffer[48];
    formatMoney(amount, buffer);
    cout << buffer;
}

void printMoneyRight(double amount, int width)
{
    char buffer[48];
    formatMoney(amount, buffer);
    printRight(buffer, width);
}

void printNumberRight(double amount, int width)
{
    char buffer[48];
    formatNumber(amount, buffer);
    printRight(buffer, width);
}

void printDivider(char symbol, int length)
{
    for (int i = 0; i < length; i++)
    {
        cout << symbol;
    }
    cout << "\n";
}

/* One row of the totals area on a receipt: label + right-aligned money. */
void printAmountRow(const char label[], double amount, bool isNegative)
{
    printSpaces(22);
    printLeft(label, 28);
    if (isNegative)
    {
        printMoneyRight(-amount, 16);
    }
    else
    {
        printMoneyRight(amount, 16);
    }
    cout << "\n";
}

/* ============================================================================
   SECTION 5 : STARTING DATA (PRODUCTS AND COUPONS)
   ============================================================================ */

void addInitialProduct(const char name[], double price, int stock)
{
    if (productCount >= MAX_PRODUCTS)
    {
        return;
    }
    copyText(productName[productCount], NAME_LEN, name);
    productPrice[productCount] = price;
    productStock[productCount] = stock;
    productCount++;
}

void initializeProducts()
{
    productCount = 0;
    addInitialProduct("Milk Pack 1L",          320.00, 50);
    addInitialProduct("Brown Bread",           180.00, 35);
    addInitialProduct("Eggs Dozen",            340.00, 30);
    addInitialProduct("Basmati Rice 5kg",     2450.00, 20);
    addInitialProduct("Cooking Oil 5L",       2650.00, 15);
    addInitialProduct("Sugar 1kg",             190.00, 60);
    addInitialProduct("Tea Pack 200g",         560.00, 30);
    addInitialProduct("Wheat Flour 10kg",     1350.00, 25);
    addInitialProduct("Cola 1.5L",             220.00, 48);
    addInitialProduct("Mineral Water 1.5L",    100.00, 80);
    addInitialProduct("Potato Chips",          150.00, 70);
    addInitialProduct("Chocolate Bar",         250.00, 45);
    addInitialProduct("Laundry Detergent 1kg", 780.00, 25);
    addInitialProduct("Dishwash Liquid",       420.00, 30);
    addInitialProduct("Toothpaste 150g",       350.00, 40);
    addInitialProduct("Shampoo 200ml",         690.00, 28);
    addInitialProduct("Bath Soap",             170.00, 65);
    addInitialProduct("Tissue Box",            280.00, 40);
    addInitialProduct("Apples 1kg",            380.00, 30);
    addInitialProduct("Bananas Dozen",         240.00, 35);
    addInitialProduct("Chicken 1kg",           850.00, 20);
    addInitialProduct("Yogurt 500g",           220.00, 30);
    addInitialProduct("Cheese 200g",           640.00, 18);
    addInitialProduct("Orange Juice 1L",       390.00, 30);
    addInitialProduct("Biscuits Family Pack",  210.00, 55);
    addInitialProduct("Hand Sanitizer 250ml",  450.00, 25);
}

void addInitialCoupon(const char code[], int type, double value, double minBill)
{
    if (couponCount >= MAX_COUPONS)
    {
        return;
    }
    copyText(couponCode[couponCount], CODE_LEN, code);
    couponType[couponCount] = type;
    couponValue[couponCount] = value;
    couponMinBill[couponCount] = minBill;
    couponActive[couponCount] = true;
    couponUsed[couponCount] = false;
    couponCount++;
}

void initializeCoupons()
{
    couponCount = 0;
    addInitialCoupon("SAVE10",   1,   10.0,    0.0);
    addInitialCoupon("SAVE20",   1,   20.0, 3000.0);
    addInitialCoupon("MEGA25",   1,   25.0, 6000.0);
    addInitialCoupon("FLAT500",  2,  500.0, 2500.0);
    addInitialCoupon("FLAT1000", 2, 1000.0, 5000.0);
    addInitialCoupon("EID15",    1,   15.0, 1500.0);
}

/* ============================================================================
   SECTION 6 : PRODUCT AND COUPON LOOKUP / VALIDATION
   ============================================================================ */

int findProductExact(const char name[])
{
    for (int i = 0; i < productCount; i++)
    {
        if (equalIgnoreCase(productName[i], name))
        {
            return i;
        }
    }
    return -1;
}

/* Finds all products containing 'term'. Fills matches[] and returns count. */
int findProductMatches(const char term[], int matches[], int maxMatches)
{
    int count = 0;
    for (int i = 0; i < productCount && count < maxMatches; i++)
    {
        if (containsIgnoreCase(productName[i], term))
        {
            matches[count] = i;
            count++;
        }
    }
    return count;
}

int findCoupon(const char code[])
{
    for (int i = 0; i < couponCount; i++)
    {
        if (equalIgnoreCase(couponCode[i], code))
        {
            return i;
        }
    }
    return -1;
}

void normalizeCouponCode(const char raw[], char out[], int outSize)
{
    copyText(out, outSize, raw);
    trimText(out);
    toUpperText(out);
}

/* Actual discount of a coupon on the amount after membership discount. */
double calculateCouponDiscount(int couponIndex, double amountAfterMembership)
{
    if (couponIndex < 0 || couponIndex >= couponCount)
    {
        return 0.0;
    }

    double discount = 0.0;
    if (couponType[couponIndex] == 1)
    {
        discount = amountAfterMembership * couponValue[couponIndex] / 100.0;
    }
    else
    {
        discount = couponValue[couponIndex];
    }

    discount = roundTo2(discount);
    if (discount > amountAfterMembership)
    {
        discount = amountAfterMembership;
    }
    if (discount < 0.0)
    {
        discount = 0.0;
    }
    return discount;
}

/*
   Validates a coupon in five visible steps:
     Step 1: format check (length and allowed characters)
     Step 2: search the coupon database
     Step 3: availability (active and not already used)
     Step 4: minimum bill requirement
     Step 5: accepted, with the discount described
   Returns coupon index if valid, otherwise -1.
*/
int validateCoupon(const char rawCode[], double billBeforeDiscounts,
                   double afterMembership)
{
    char code[CODE_LEN];
    normalizeCouponCode(rawCode, code, CODE_LEN);
    int len = textLength(code);

    cout << "\n  +---------------------- COUPON VALIDATION ----------------------+\n";
    cout << "  [Step 1] Format check (4-12 letters/digits) : ";
    if (len < 4 || len > 12)
    {
        cout << "FAILED\n";
        cout << "           Reason: Coupon code must be 4 to 12 characters long.\n";
        cout << "  +----------------------------------------------------------------+\n";
        return -1;
    }
    if (!isAlphaNumericText(code))
    {
        cout << "FAILED\n";
        cout << "           Reason: Coupon code may contain only letters and digits.\n";
        cout << "  +----------------------------------------------------------------+\n";
        return -1;
    }
    cout << "PASSED (" << code << ")\n";

    cout << "  [Step 2] Search coupon database             : ";
    int idx = findCoupon(code);
    if (idx < 0)
    {
        cout << "FAILED\n";
        cout << "           Reason: Coupon code \"" << code << "\" does not exist.\n";
        cout << "  +----------------------------------------------------------------+\n";
        return -1;
    }
    cout << "PASSED (coupon found)\n";

    cout << "  [Step 3] Check coupon availability          : ";
    if (!couponActive[idx])
    {
        cout << "FAILED\n";
        cout << "           Reason: This coupon is currently inactive.\n";
        cout << "  +----------------------------------------------------------------+\n";
        return -1;
    }
    if (couponUsed[idx])
    {
        cout << "FAILED\n";
        cout << "           Reason: This coupon has already been used in this session.\n";
        cout << "  +----------------------------------------------------------------+\n";
        return -1;
    }
    cout << "PASSED (active and unused)\n";

    cout << "  [Step 4] Check minimum bill requirement     : ";
    if (billBeforeDiscounts + 0.005 < couponMinBill[idx])
    {
        cout << "FAILED\n";
        cout << "           Reason: Minimum bill is ";
        printMoney(couponMinBill[idx]);
        cout << " but bill before discounts is ";
        printMoney(billBeforeDiscounts);
        cout << ".\n";
        cout << "  +----------------------------------------------------------------+\n";
        return -1;
    }
    cout << "PASSED";
    if (couponMinBill[idx] > 0.0)
    {
        cout << " (minimum bill ";
        printMoney(couponMinBill[idx]);
        cout << " met)";
    }
    cout << "\n";

    cout << "  [Step 5] Coupon accepted                    : ";
    if (couponType[idx] == 1)
    {
        cout << "Percentage coupon - " << couponValue[idx] << "% off the bill\n";
    }
    else
    {
        cout << "Flat coupon - ";
        printMoney(couponValue[idx]);
        cout << " off the bill\n";
    }
    cout << "  +----------------------------------------------------------------+\n";

    double estimated = calculateCouponDiscount(idx, afterMembership);
    cout << "  Estimated coupon discount on this bill: ";
    printMoney(estimated);
    cout << "\n";
    return idx;
}

/* ============================================================================
   SECTION 7 : CATALOG, COUPON LIST AND CART DISPLAY
   ============================================================================ */

void getStockStatus(int stock, char status[], int statusSize)
{
    if (stock <= 0)
    {
        copyText(status, statusSize, "Out of Stock");
    }
    else if (stock <= 5)
    {
        copyText(status, statusSize, "Low Stock");
    }
    else
    {
        copyText(status, statusSize, "In Stock");
    }
}

void printProductCatalog(bool adminView)
{
    if (productCount == 0)
    {
        cout << "  No products available.\n";
        return;
    }

    char num[16];
    char stockText[16];
    char status[16];

    if (adminView)
    {
        cout << "  ";
        printRight("No", 3);
        cout << "  ";
        printLimitedLeft("Product Name", 26);
        cout << "  ";
        printRight("Price", 12);
        cout << "  ";
        printRight("Stock", 6);
        cout << "  ";
        printRight("Stock Value", 14);
        cout << "\n";
        printDivider('-', 74);

        double totalValue = 0.0;
        for (int i = 0; i < productCount; i++)
        {
            intToText(i + 1, num);
            cout << "  ";
            printRight(num, 3);
            cout << "  ";
            printLimitedLeft(productName[i], 26);
            cout << "  ";
            printMoneyRight(productPrice[i], 12);
            cout << "  ";
            intToText(productStock[i], stockText);
            printRight(stockText, 6);
            cout << "  ";
            double stockValue = roundTo2(productPrice[i] * productStock[i]);
            totalValue = totalValue + stockValue;
            printMoneyRight(stockValue, 14);
            cout << "\n";
        }
        printDivider('-', 74);
        cout << "  Total products: " << productCount << "   |   Total inventory value: ";
        printMoney(roundTo2(totalValue));
        cout << "\n";
    }
    else
    {
        cout << "  ";
        printRight("No", 3);
        cout << "  ";
        printLimitedLeft("Product Name", 26);
        cout << "  ";
        printRight("Price", 12);
        cout << "  ";
        printRight("Stock", 6);
        cout << "  ";
        printLimitedLeft("Status", 12);
        cout << "\n";
        printDivider('-', 70);

        for (int i = 0; i < productCount; i++)
        {
            intToText(i + 1, num);
            cout << "  ";
            printRight(num, 3);
            cout << "  ";
            printLimitedLeft(productName[i], 26);
            cout << "  ";
            printMoneyRight(productPrice[i], 12);
            cout << "  ";
            intToText(productStock[i], stockText);
            printRight(stockText, 6);
            cout << "  ";
            getStockStatus(productStock[i], status, 16);
            printLimitedLeft(status, 12);
            cout << "\n";
        }
        printDivider('-', 70);
        cout << "  Total products in catalog: " << productCount << "\n";
    }
}

void printCouponList(bool adminView)
{
    if (couponCount == 0)
    {
        cout << "  No coupons available.\n";
        return;
    }

    char num[16];
    char benefit[48];
    char plainValue[24];
    char status[16];

    cout << "  ";
    printRight("No", 2);
    cout << "  ";
    printLimitedLeft("Code", 12);
    cout << "  ";
    printLimitedLeft("Benefit", 20);
    cout << "  ";
    printRight("Min Bill", 13);
    cout << "  ";
    printLimitedLeft("Status", 10);
    cout << "\n";
    printDivider('-', 70);

    for (int i = 0; i < couponCount; i++)
    {
        intToText(i + 1, num);

        benefit[0] = '\0';
        if (couponType[i] == 1)
        {
            formatPlainNumber(couponValue[i], plainValue);
            int pos = appendText(benefit, 0, plainValue);
            appendText(benefit, pos, "% off");
        }
        else
        {
            formatPlainNumber(couponValue[i], plainValue);
            int pos = appendText(benefit, 0, "Flat Rs. ");
            pos = appendText(benefit, pos, plainValue);
            appendText(benefit, pos, " off");
        }

        if (adminView)
        {
            if (!couponActive[i])
            {
                copyText(status, 16, "Inactive");
            }
            else if (couponUsed[i])
            {
                copyText(status, 16, "Used");
            }
            else
            {
                copyText(status, 16, "Available");
            }
        }
        else
        {
            if (couponActive[i] && !couponUsed[i])
            {
                copyText(status, 16, "Available");
            }
            else
            {
                copyText(status, 16, "Unavailable");
            }
        }

        cout << "  ";
        printRight(num, 2);
        cout << "  ";
        printLimitedLeft(couponCode[i], 12);
        cout << "  ";
        printLimitedLeft(benefit, 20);
        cout << "  ";
        printMoneyRight(couponMinBill[i], 13);
        cout << "  ";
        printLimitedLeft(status, 10);
        cout << "\n";
    }
    printDivider('-', 70);
}

int findCartLineById(int productId)
{
    for (int i = 0; i < cartCount; i++)
    {
        if (cartProductId[i] == productId)
        {
            return i;
        }
    }
    return -1;
}

int quantityInCart(int productId)
{
    int line = findCartLineById(productId);
    if (line >= 0)
    {
        return cartQty[line];
    }
    return 0;
}

int cartUnits()
{
    int total = 0;
    for (int i = 0; i < cartCount; i++)
    {
        total = total + cartQty[i];
    }
    return total;
}

double cartLineTotal(int line)
{
    if (line < 0 || line >= cartCount)
    {
        return 0.0;
    }
    return roundTo2(productPrice[cartProductId[line]] * cartQty[line]);
}

double cartSubtotal()
{
    double total = 0.0;
    for (int i = 0; i < cartCount; i++)
    {
        total = total + cartLineTotal(i);
    }
    return roundTo2(total);
}

void clearCart()
{
    cartCount = 0;
}

void printCart()
{
    if (cartCount == 0)
    {
        cout << "\n  Your cart is empty.\n";
        return;
    }

    char num[16];
    char qtyText[16];

    cout << "\n  ---------------------------------- CART ----------------------------------\n";
    cout << "  ";
    printRight("#", 2);
    cout << "  ";
    printLimitedLeft("Item", 26);
    cout << "  ";
    printRight("Qty", 5);
    cout << "  ";
    printRight("Unit Price", 12);
    cout << "  ";
    printRight("Line Total", 13);
    cout << "\n";
    printDivider('-', 74);

    for (int i = 0; i < cartCount; i++)
    {
        int id = cartProductId[i];
        intToText(i + 1, num);
        intToText(cartQty[i], qtyText);

        cout << "  ";
        printRight(num, 2);
        cout << "  ";
        printLimitedLeft(productName[id], 26);
        cout << "  ";
        printRight(qtyText, 5);
        cout << "  ";
        printMoneyRight(productPrice[id], 12);
        cout << "  ";
        printMoneyRight(cartLineTotal(i), 13);
        cout << "\n";
    }
    printDivider('-', 74);

    double subtotal = cartSubtotal();
    double tax = roundTo2(subtotal * TAX_RATE);
    double beforeDiscounts = roundTo2(subtotal + tax);

    cout << "  Units in cart: " << cartUnits() << "   |   Cart lines: " << cartCount << "\n";
    cout << "  Subtotal                     : ";
    printMoney(subtotal);
    cout << "\n";
    cout << "  Sales Tax (18%)              : ";
    printMoney(tax);
    cout << "\n";
    cout << "  Estimated Total (pre-disc.)  : ";
    printMoney(beforeDiscounts);
    cout << "\n";
}

/* ============================================================================
   SECTION 8 : RECEIPT PRINTING (LIVE BILL AND STORED BILL)
   ============================================================================ */

/*
   Prints a complete bill. It is used for the live receipt right after payment
   and also by the Admin Panel to re-display any stored bill.
*/
void printBill(int billNo, const char cashier[], const char customer[],
               double subtotal, double tax, double beforeDiscounts,
               bool isMember, double memberDiscount,
               const char couponCode[], double couponDiscount,
               double finalTotal, int paymentMethod, double tendered,
               double change, int itemCount, const int itemIds[],
               const int itemQtys[], const double itemPrices[],
               const double itemTotals[])
{
    char build[140];
    char leftLine[100];
    char rightLine[60];
    char num[16];

    printDivider('=', 66);
    printCentered(STORE_NAME, 66);

    build[0] = '\0';
    int pos = appendText(build, 0, STORE_ADDRESS);
    pos = appendText(build, pos, " | ");
    appendText(build, pos, STORE_PHONE);
    printCentered(build, 66);

    printDivider('=', 66);

    /* Bill number and session date */
    leftLine[0] = '\0';
    pos = appendText(leftLine, 0, "Bill No : ");
    intToText(billNo, num);
    appendText(leftLine, pos, num);
    copyText(rightLine, 60, "Date : Today's Session");
    printLimitedLeft(leftLine, 38);
    printLimitedLeft(rightLine, 28);
    cout << "\n";

    /* Cashier and customer */
    leftLine[0] = '\0';
    pos = appendText(leftLine, 0, "Cashier : ");
    appendText(leftLine, pos, cashier);
    rightLine[0] = '\0';
    pos = appendText(rightLine, 0, "Customer : ");
    appendText(rightLine, pos, customer);
    printLimitedLeft(leftLine, 38);
    printLimitedLeft(rightLine, 28);
    cout << "\n";

    printDivider('-', 66);

    /* Items table header */
    cout << "  ";
    printRight("#", 2);
    cout << "  ";
    printLimitedLeft("Item", 25);
    cout << "  ";
    printRight("Qty", 4);
    cout << "  ";
    printRight("Unit Price", 12);
    cout << "  ";
    printRight("Line Total", 13);
    cout << "\n";
    printDivider('-', 66);

    /* Items */
    for (int i = 0; i < itemCount; i++)
    {
        intToText(i + 1, num);
        cout << "  ";
        printRight(num, 2);
        cout << "  ";
        printLimitedLeft(productName[itemIds[i]], 25);
        cout << "  ";
        intToText(itemQtys[i], num);
        printRight(num, 4);
        cout << "  ";
        printMoneyRight(itemPrices[i], 12);
        cout << "  ";
        printMoneyRight(itemTotals[i], 13);
        cout << "\n";
    }
    printDivider('-', 66);

    /* Totals */
    printAmountRow("Subtotal:", subtotal, false);
    printAmountRow("Sales Tax (18%):", tax, false);
    printAmountRow("Bill before Discounts:", beforeDiscounts, false);

    if (isMember)
    {
        printAmountRow("Membership Discount (15%):", memberDiscount, true);
    }

    if (!equalText(couponCode, "NONE"))
    {
        char label[48];
        label[0] = '\0';
        int labelPos = appendText(label, 0, "Coupon (");
        labelPos = appendText(label, labelPos, couponCode);
        appendText(label, labelPos, "):");
        printAmountRow(label, couponDiscount, true);
    }

    printDivider('-', 66);
    printAmountRow("TOTAL PAYABLE:", finalTotal, false);

    if (paymentMethod == 1)
    {
        printAmountRow("Cash Received:", tendered, false);
        printAmountRow("Change Returned:", change, false);
    }
    else
    {
        printAmountRow("Paid by Card:", finalTotal, false);
    }

    printDivider('=', 66);
    printCentered("Thank you for shopping at SmartMart! Please visit again.", 66);
    printDivider('=', 66);
}

void printStoredBill(int index)
{
    printBill(index + 1,
              transCashier[index],
              transCustomer[index],
              transSubtotal[index],
              transTax[index],
              transBeforeDiscount[index],
              transMember[index],
              transMemberDiscount[index],
              transCouponCode[index],
              transCouponDiscount[index],
              transTotal[index],
              transPayment[index],
              transTendered[index],
              transChange[index],
              transItemCount[index],
              transItemId[index],
              transItemQty[index],
              transItemPrice[index],
              transItemTotal[index]);
}

/* ============================================================================
   SECTION 9 : CASHIER OPERATIONS (ADD, REMOVE, CLEAR, CHECKOUT)
   ============================================================================ */

void addItemFlow()
{
    char input[INPUT_LEN];
    int matches[10];

    if (cartCount >= MAX_CART_ITEMS)
    {
        cout << "\n  [!] Cart is full (" << MAX_CART_ITEMS << " different items max).\n";
        return;
    }

    while (!g_inputEnded)
    {
        if (!readText("\n  Enter item name or part of name (0 to cancel): ",
                      input, INPUT_LEN))
        {
            return;
        }
        trimText(input);

        if (input[0] == '\0')
        {
            cout << "  [!] Item name cannot be empty.\n";
            continue;
        }
        if (equalText(input, "0"))
        {
            return;
        }

        int id = findProductExact(input);

        if (id < 0)
        {
            int matchCount = findProductMatches(input, matches, 10);

            if (matchCount == 0)
            {
                cout << "  [!] No product matched \"" << input << "\".\n";
                cout << "      Check the spelling or view the Product Catalog from the main menu.\n";
                if (!askYesNo("  Try another item name? (y/n): "))
                {
                    return;
                }
                continue;
            }

            if (matchCount == 1)
            {
                id = matches[0];
                cout << "  Match found: " << productName[id];
                cout << "  |  Price: ";
                printMoney(productPrice[id]);
                cout << "  |  Stock: " << productStock[id] << "\n";
                if (!askYesNo("  Is this the correct item? (y/n): "))
                {
                    continue;
                }
            }
            else
            {
                cout << "\n  Multiple products matched \"" << input << "\":\n";
                for (int i = 0; i < matchCount; i++)
                {
                    int pid = matches[i];
                    cout << "    " << (i + 1) << ". ";
                    printLimitedLeft(productName[pid], 26);
                    cout << "  ";
                    printMoneyRight(productPrice[pid], 12);
                    cout << "   Stock: " << productStock[pid] << "\n";
                }
                if (matchCount == 10)
                {
                    cout << "    (Showing first 10 matches - type more letters to narrow the list.)\n";
                }

                int selection = readInt("  Select item number (0 to cancel): ");
                if (selection == 0 || g_inputEnded)
                {
                    return;
                }
                if (selection < 1 || selection > matchCount)
                {
                    cout << "  [!] Invalid selection. Please try again.\n";
                    continue;
                }
                id = matches[selection - 1];
            }
        }

        /* Re-check capacity in case this is a brand new cart line */
        int existingLine = findCartLineById(id);
        if (existingLine < 0 && cartCount >= MAX_CART_ITEMS)
        {
            cout << "  [!] Cart is full (" << MAX_CART_ITEMS << " different items max).\n";
            return;
        }

        int available = productStock[id] - quantityInCart(id);
        if (available <= 0)
        {
            if (productStock[id] <= 0)
            {
                cout << "  [!] " << productName[id] << " is out of stock.\n";
            }
            else
            {
                cout << "  [!] All available stock of " << productName[id]
                     << " is already in the cart.\n";
            }
            continue;
        }

        cout << "  Selected: " << productName[id];
        cout << "  |  Price: ";
        printMoney(productPrice[id]);
        cout << "  |  Available stock: " << available << "\n";

        int qty = 0;
        while (!g_inputEnded)
        {
            qty = readInt("  Enter quantity (0 to cancel): ");
            if (qty == 0)
            {
                break;
            }
            if (qty > available)
            {
                cout << "  [!] Only " << available << " unit(s) available. Enter a smaller quantity.\n";
                continue;
            }
            break;
        }

        if (qty == 0 || g_inputEnded)
        {
            return;
        }

        if (existingLine >= 0)
        {
            cartQty[existingLine] = cartQty[existingLine] + qty;
        }
        else
        {
            cartProductId[cartCount] = id;
            cartQty[cartCount] = qty;
            cartCount++;
        }

        double addedTotal = roundTo2(productPrice[id] * qty);
        cout << "  [OK] Added " << qty << " x " << productName[id];
        cout << " = ";
        printMoney(addedTotal);
        cout << "\n  Cart now has " << cartUnits() << " unit(s). Subtotal: ";
        printMoney(cartSubtotal());
        cout << "\n";
        return;
    }
}

void removeItemFlow()
{
    if (cartCount == 0)
    {
        cout << "\n  Your cart is empty. Nothing to remove.\n";
        return;
    }

    printCart();

    int lineNo = readInt("\n  Enter cart line number to remove or reduce (0 to cancel): ");
    if (lineNo == 0 || g_inputEnded)
    {
        return;
    }
    if (lineNo < 1 || lineNo > cartCount)
    {
        cout << "  [!] Invalid cart line number.\n";
        return;
    }

    int index = lineNo - 1;
    int id = cartProductId[index];
    int currentQty = cartQty[index];

    cout << "  Selected: " << productName[id];
    cout << "  |  Current quantity: " << currentQty << "\n";

    int removeQty = 0;
    while (!g_inputEnded)
    {
        removeQty = readInt("  Enter quantity to remove (0 to cancel): ");
        if (removeQty == 0)
        {
            cout << "  Removal cancelled.\n";
            return;
        }
        if (removeQty > currentQty)
        {
            cout << "  [!] You cannot remove more than " << currentQty << " unit(s).\n";
            continue;
        }
        break;
    }

    if (g_inputEnded)
    {
        return;
    }

    if (removeQty == currentQty)
    {
        for (int i = index; i < cartCount - 1; i++)
        {
            cartProductId[i] = cartProductId[i + 1];
            cartQty[i] = cartQty[i + 1];
        }
        cartCount--;
        cout << "  [OK] Removed " << productName[id] << " from the cart.\n";
    }
    else
    {
        cartQty[index] = cartQty[index] - removeQty;
        cout << "  [OK] Removed " << removeQty << " unit(s) of " << productName[id];
        cout << ". Remaining quantity: " << cartQty[index] << "\n";
    }
}

void clearCartFlow()
{
    if (cartCount == 0)
    {
        cout << "\n  Your cart is already empty.\n";
        return;
    }

    if (askYesNo("  Remove all items from the cart? (y/n): "))
    {
        clearCart();
        cout << "  [OK] Cart cleared.\n";
    }
    else
    {
        cout << "  Cart unchanged.\n";
    }
}

/*
   Checkout: membership -> coupon validation -> payment -> stock update ->
   sales log entry -> receipt. Returns true if the bill was completed.
*/
bool checkoutFlow(const char cashier[], const char customer[])
{
    if (cartCount == 0)
    {
        cout << "\n  [!] Your cart is empty. Add at least one item before checkout.\n";
        return false;
    }

    char input[INPUT_LEN];
    int ids[MAX_CART_ITEMS];
    int qtys[MAX_CART_ITEMS];
    double prices[MAX_CART_ITEMS];
    double totals[MAX_CART_ITEMS];

    printCart();

    double subtotal = cartSubtotal();
    for (int i = 0; i < cartCount; i++)
    {
        ids[i] = cartProductId[i];
        qtys[i] = cartQty[i];
        prices[i] = productPrice[ids[i]];
        totals[i] = roundTo2(prices[i] * qtys[i]);
    }

    double tax = roundTo2(subtotal * TAX_RATE);
    double beforeDiscounts = roundTo2(subtotal + tax);

    /* ---------- Membership ---------- */
    cout << "\n  ---------- DISCOUNTS ----------\n";
    cout << "  Bill before discounts: ";
    printMoney(beforeDiscounts);
    cout << "  (Subtotal ";
    printMoney(subtotal);
    cout << " + 18% tax ";
    printMoney(tax);
    cout << ")\n";

    bool isMember = askYesNo("  Does the customer have a membership card? (y/n): ");
    if (g_inputEnded)
    {
        return false;
    }

    double memberDiscount = 0.0;
    if (isMember)
    {
        memberDiscount = roundTo2(beforeDiscounts * MEMBER_RATE);
        cout << "  Membership discount (15%): -";
        printMoney(memberDiscount);
        cout << "\n";
    }

    double afterMembership = roundTo2(beforeDiscounts - memberDiscount);
    cout << "  Amount after membership: ";
    printMoney(afterMembership);
    cout << "\n";

    /* ---------- Coupon ---------- */
    int appliedCoupon = -1;
    char appliedCode[CODE_LEN];
    copyText(appliedCode, CODE_LEN, "NONE");
    double couponDiscount = 0.0;

    bool hasCoupon = askYesNo("  Does the customer have a coupon code? (y/n): ");
    if (g_inputEnded)
    {
        return false;
    }

    if (hasCoupon)
    {
        for (int attempt = 1; attempt <= 3 && !g_inputEnded; attempt++)
        {
            cout << "\n  Enter coupon code (attempt " << attempt
                 << " of 3, or press Enter to skip): ";
            if (!readLine(input, INPUT_LEN))
            {
                if (g_inputEnded)
                {
                    return false;
                }
                cout << "  [!] Input is too long. Please try again.\n";
                continue;
            }
            trimText(input);

            if (input[0] == '\0')
            {
                cout << "  Coupon entry skipped.\n";
                break;
            }

            int couponIndex = validateCoupon(input, beforeDiscounts, afterMembership);
            if (couponIndex >= 0)
            {
                appliedCoupon = couponIndex;
                normalizeCouponCode(input, appliedCode, CODE_LEN);
                couponDiscount = calculateCouponDiscount(couponIndex, afterMembership);
                break;
            }

            if (attempt < 3)
            {
                cout << "  Please check the reason above and try again.\n";
            }
        }

        if (appliedCoupon < 0 && !g_inputEnded)
        {
            cout << "\n  No valid coupon was applied. Continuing without a coupon discount.\n";
        }
    }

    if (g_inputEnded)
    {
        return false;
    }

    double finalTotal = roundTo2(afterMembership - couponDiscount);
    if (finalTotal < 0.0)
    {
        finalTotal = 0.0;
    }

    /* ---------- Final bill summary ---------- */
    cout << "\n  ----------------------- BILL SUMMARY -----------------------\n";
    cout << "  Subtotal                 : ";
    printMoney(subtotal);
    cout << "\n  Sales Tax (18%)          : ";
    printMoney(tax);
    cout << "\n  Bill before Discounts    : ";
    printMoney(beforeDiscounts);
    if (isMember)
    {
        cout << "\n  Membership Discount      : -";
        printMoney(memberDiscount);
    }
    if (appliedCoupon >= 0)
    {
        cout << "\n  Coupon Discount          : -";
        printMoney(couponDiscount);
        cout << "   [Code: " << appliedCode << "]";
    }
    if (!isMember && appliedCoupon < 0)
    {
        cout << "\n  Discounts                : None";
    }
    cout << "\n  -------------------------------------------------------------\n";
    cout << "  TOTAL PAYABLE            : ";
    printMoney(finalTotal);
    cout << "\n  -------------------------------------------------------------\n";

    /* ---------- Payment ---------- */
    int paymentMethod = 0;
    double tendered = 0.0;
    double change = 0.0;
    bool paid = false;

    while (!paid && !g_inputEnded)
    {
        cout << "\n  Payment method:\n";
        cout << "    1. Cash\n";
        cout << "    2. Card\n";
        cout << "    0. Cancel bill (cart will be kept)\n";

        int choice = readInt("  Select payment method: ");
        if (g_inputEnded)
        {
            return false;
        }

        switch (choice)
        {
            case 0:
                cout << "  Checkout cancelled. Your cart is unchanged.\n";
                return false;

            case 1:
            {
                cout << "  Amount payable: ";
                printMoney(finalTotal);
                cout << "\n";
                double received = readAmountInput("  Cash received: Rs. ");
                if (g_inputEnded)
                {
                    return false;
                }
                if (received + 0.005 < finalTotal)
                {
                    cout << "  [!] Insufficient cash. Short by ";
                    printMoney(roundTo2(finalTotal - received));
                    cout << "\n";
                }
                else
                {
                    tendered = roundTo2(received);
                    change = roundTo2(received - finalTotal);
                    paymentMethod = 1;
                    paid = true;
                }
                break;
            }

            case 2:
            {
                cout << "  Processing card payment of ";
                printMoney(finalTotal);
                cout << "... APPROVED.\n";
                tendered = finalTotal;
                change = 0.0;
                paymentMethod = 2;
                paid = true;
                break;
            }

            default:
                cout << "  [!] Invalid option. Please choose 0, 1 or 2.\n";
                break;
        }
    }

    if (!paid)
    {
        return false;
    }

    /* ---------- Complete the sale ---------- */
    for (int i = 0; i < cartCount; i++)
    {
        productStock[ids[i]] = productStock[ids[i]] - qtys[i];
        if (productStock[ids[i]] < 0)
        {
            productStock[ids[i]] = 0;
        }
    }

    if (appliedCoupon >= 0)
    {
        couponUsed[appliedCoupon] = true;
    }

    int billNo = transactionCount + 1;

    if (transactionCount < MAX_TRANSACTIONS)
    {
        int t = transactionCount;
        copyText(transCashier[t], PERSON_LEN, cashier);
        copyText(transCustomer[t], PERSON_LEN, customer);
        transSubtotal[t] = subtotal;
        transTax[t] = tax;
        transBeforeDiscount[t] = beforeDiscounts;
        transMember[t] = isMember;
        transMemberDiscount[t] = memberDiscount;
        if (appliedCoupon >= 0)
        {
            copyText(transCouponCode[t], CODE_LEN, appliedCode);
        }
        else
        {
            copyText(transCouponCode[t], CODE_LEN, "NONE");
        }
        transCouponDiscount[t] = couponDiscount;
        transTotal[t] = finalTotal;
        transPayment[t] = paymentMethod;
        transTendered[t] = tendered;
        transChange[t] = change;
        transItemCount[t] = cartCount;
        for (int i = 0; i < cartCount; i++)
        {
            transItemId[t][i] = ids[i];
            transItemQty[t][i] = qtys[i];
            transItemPrice[t][i] = prices[i];
            transItemTotal[t][i] = totals[i];
        }
        transactionCount++;
    }
    else
    {
        cout << "\n  [Warning] Daily sales log is full (" << MAX_TRANSACTIONS
             << " bills). This receipt will not appear in the admin report.\n";
    }

    cout << "\n";
    printBill(billNo, cashier, customer, subtotal, tax, beforeDiscounts,
              isMember, memberDiscount, appliedCode, couponDiscount,
              finalTotal, paymentMethod, tendered, change,
              cartCount, ids, qtys, prices, totals);

    clearCart();
    cout << "\n  [OK] Bill No. " << billNo << " completed. Stock updated, sales log saved.\n";
    cout << "  Press Enter to continue...";
    readLine(input, INPUT_LEN);
    return true;
}

/* ============================================================================
   SECTION 10 : BILLING MENU AND CASHIER DESK
   ============================================================================ */

/* Returns true if a bill was completed, false if user cancelled to main menu. */
bool billingMenu(const char cashier[], const char customer[])
{
    while (!g_inputEnded)
    {
        cout << "\n  ====================== BILLING MENU ======================\n";
        cout << "  Cashier: " << cashier << "   |   Customer: " << customer << "\n";
        cout << "  Cart: " << cartCount << " line(s), " << cartUnits() << " unit(s)\n";
        printDivider('-', 59);
        cout << "    1. Add Item by Name\n";
        cout << "    2. View Cart\n";
        cout << "    3. Remove / Reduce Item in Cart\n";
        cout << "    4. Clear Cart\n";
        cout << "    5. Checkout & Print Receipt\n";
        cout << "    0. Cancel Bill & Return to Main Menu\n";
        printDivider('-', 59);

        int choice = readInt("  Choose an option: ");
        if (g_inputEnded)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                addItemFlow();
                break;

            case 2:
                printCart();
                break;

            case 3:
                removeItemFlow();
                break;

            case 4:
                clearCartFlow();
                break;

            case 5:
                if (checkoutFlow(cashier, customer))
                {
                    return true;
                }
                break;

            case 0:
                if (cartCount > 0)
                {
                    if (!askYesNo("  Discard this bill and return to main menu? (y/n): "))
                    {
                        break;
                    }
                }
                clearCart();
                cout << "  Bill cancelled. Returning to main menu...\n";
                return false;

            default:
                cout << "  [!] Invalid option. Please choose 0 to 5.\n";
                break;
        }
    }
    return false;
}

void cashierDesk()
{
    char cashier[PERSON_LEN];
    char customer[PERSON_LEN];
    char input[INPUT_LEN];

    cout << "\n";
    printDivider('=', 66);
    printCentered("CASHIER DESK", 66);
    printDivider('=', 66);

    if (!readText("  Enter cashier name (Press Enter for 'Cashier'): ", input, INPUT_LEN))
    {
        return;
    }
    trimText(input);
    if (input[0] == '\0')
    {
        copyText(cashier, PERSON_LEN, "Cashier");
    }
    else
    {
        copyText(cashier, PERSON_LEN, input);
    }

    while (!g_inputEnded)
    {
        clearCart();
        cout << "\n  ------------------------- NEW CUSTOMER -------------------------\n";

        if (!readText("  Enter customer name (Enter for 'Walk-in Customer', 0 to exit): ",
                      input, INPUT_LEN))
        {
            break;
        }
        trimText(input);

        if (equalText(input, "0"))
        {
            cout << "  Returning to main menu...\n";
            break;
        }
        if (input[0] == '\0')
        {
            copyText(customer, PERSON_LEN, "Walk-in Customer");
        }
        else
        {
            copyText(customer, PERSON_LEN, input);
        }

        bool billCompleted = billingMenu(cashier, customer);
        if (!billCompleted)
        {
            break;
        }
    }
}

/* ============================================================================
   SECTION 11 : ADMIN PANEL - SALES REPORTS
   ============================================================================ */

void viewSalesReport()
{
    cout << "\n  ======================= DAILY SALES REPORT =======================\n";

    if (transactionCount == 0)
    {
        cout << "  No sales have been recorded yet today.\n";
        return;
    }

    char num[24];

    cout << "  ";
    printRight("Bill", 4);
    cout << "  ";
    printLimitedLeft("Customer", 16);
    cout << "  ";
    printRight("Items", 5);
    cout << "  ";
    printRight("Subtotal", 11);
    cout << "  ";
    printRight("Tax", 10);
    cout << "  ";
    printRight("Discount", 10);
    cout << "  ";
    printRight("Total", 12);
    cout << "  ";
    printLeft("Pay", 4);
    cout << "\n";
    printDivider('-', 88);

    double totalRevenue = 0.0;
    double totalTax = 0.0;
    double totalDiscount = 0.0;

    for (int t = 0; t < transactionCount; t++)
    {
        intToText(t + 1, num);
        cout << "  ";
        printRight(num, 4);
        cout << "  ";
        printLimitedLeft(transCustomer[t], 16);
        cout << "  ";
        intToText(transItemCount[t], num);
        printRight(num, 5);
        cout << "  ";
        printNumberRight(transSubtotal[t], 11);
        cout << "  ";
        printNumberRight(transTax[t], 10);
        cout << "  ";
        printNumberRight(roundTo2(transMemberDiscount[t] + transCouponDiscount[t]), 10);
        cout << "  ";
        printNumberRight(transTotal[t], 12);
        cout << "  ";
        if (transPayment[t] == 1)
        {
            printLeft("Cash", 4);
        }
        else
        {
            printLeft("Card", 4);
        }
        cout << "\n";

        totalRevenue = totalRevenue + transTotal[t];
        totalTax = totalTax + transTax[t];
        totalDiscount = totalDiscount + transMemberDiscount[t] + transCouponDiscount[t];
    }

    printDivider('-', 88);
    cout << "  Bills: " << transactionCount;
    cout << "   |   Net Revenue: ";
    printMoney(roundTo2(totalRevenue));
    cout << "   |   Tax Collected: ";
    printMoney(roundTo2(totalTax));
    cout << "   |   Discounts Given: ";
    printMoney(roundTo2(totalDiscount));
    cout << "\n";
    cout << "  Note: Amount columns are in Rupees (Rs.).\n";
}

void showSalesSummary()
{
    cout << "\n  ======================== SALES SUMMARY ========================\n";

    if (transactionCount == 0)
    {
        cout << "  No sales have been recorded yet today.\n";
        return;
    }

    int unitsSold = 0;
    int memberBills = 0;
    int couponBills = 0;
    int cashBills = 0;
    int cardBills = 0;

    double totalSubtotal = 0.0;
    double totalTax = 0.0;
    double totalMemberDiscount = 0.0;
    double totalCouponDiscount = 0.0;
    double totalRevenue = 0.0;

    int highestBillNo = 1;
    double highestBillAmount = transTotal[0];

    int unitsByProduct[MAX_PRODUCTS];
    double revenueByProduct[MAX_PRODUCTS];
    for (int i = 0; i < MAX_PRODUCTS; i++)
    {
        unitsByProduct[i] = 0;
        revenueByProduct[i] = 0.0;
    }

    for (int t = 0; t < transactionCount; t++)
    {
        totalSubtotal = totalSubtotal + transSubtotal[t];
        totalTax = totalTax + transTax[t];
        totalMemberDiscount = totalMemberDiscount + transMemberDiscount[t];
        totalCouponDiscount = totalCouponDiscount + transCouponDiscount[t];
        totalRevenue = totalRevenue + transTotal[t];

        if (transMember[t])
        {
            memberBills++;
        }
        if (transCouponDiscount[t] > 0.0)
        {
            couponBills++;
        }
        if (transPayment[t] == 1)
        {
            cashBills++;
        }
        else
        {
            cardBills++;
        }
        if (transTotal[t] > highestBillAmount)
        {
            highestBillAmount = transTotal[t];
            highestBillNo = t + 1;
        }

        for (int j = 0; j < transItemCount[t]; j++)
        {
            unitsSold = unitsSold + transItemQty[t][j];
            int pid = transItemId[t][j];
            if (pid >= 0 && pid < MAX_PRODUCTS)
            {
                unitsByProduct[pid] = unitsByProduct[pid] + transItemQty[t][j];
                revenueByProduct[pid] = revenueByProduct[pid] + transItemTotal[t][j];
            }
        }
    }

    int bestId = -1;
    for (int i = 0; i < productCount; i++)
    {
        if (unitsByProduct[i] <= 0)
        {
            continue;
        }
        if (bestId < 0 ||
            unitsByProduct[i] > unitsByProduct[bestId] ||
            (unitsByProduct[i] == unitsByProduct[bestId] &&
             revenueByProduct[i] > revenueByProduct[bestId]))
        {
            bestId = i;
        }
    }

    double totalDiscount = roundTo2(totalMemberDiscount + totalCouponDiscount);
    double averageBill = roundTo2(totalRevenue / transactionCount);

    cout << "  Bills generated today            : " << transactionCount << "\n";
    cout << "  Units sold                       : " << unitsSold << "\n";
    cout << "  Gross sales (before tax)         : ";
    printMoney(roundTo2(totalSubtotal));
    cout << "\n  Sales tax collected (18%)        : ";
    printMoney(roundTo2(totalTax));
    cout << "\n  Membership discounts given       : ";
    printMoney(roundTo2(totalMemberDiscount));
    cout << "\n  Coupon discounts given           : ";
    printMoney(roundTo2(totalCouponDiscount));
    cout << "\n  Total discounts given            : ";
    printMoney(totalDiscount);
    cout << "\n  Net revenue collected            : ";
    printMoney(roundTo2(totalRevenue));
    cout << "\n  Average bill value               : ";
    printMoney(averageBill);
    cout << "\n  Highest bill                     : Bill No. " << highestBillNo << " - ";
    printMoney(highestBillAmount);
    cout << "\n";

    if (bestId >= 0)
    {
        cout << "  Best-selling product             : " << productName[bestId]
             << " (" << unitsByProduct[bestId] << " units, ";
        printMoney(roundTo2(revenueByProduct[bestId]));
        cout << " revenue)\n";
    }
    else
    {
        cout << "  Best-selling product             : N/A\n";
    }

    cout << "  Membership bills / Coupon bills  : " << memberBills << " / " << couponBills << "\n";
    cout << "  Cash bills / Card bills          : " << cashBills << " / " << cardBills << "\n";
}

void viewBillDetails()
{
    cout << "\n  ======================== VIEW COMPLETE BILL ========================\n";

    if (transactionCount == 0)
    {
        cout << "  No sales have been recorded yet today.\n";
        return;
    }

    cout << "  Bills available: 1 to " << transactionCount << "\n";
    int billNo = readInt("  Enter bill number to view (0 to cancel): ");
    if (billNo == 0 || g_inputEnded)
    {
        return;
    }
    if (billNo < 1 || billNo > transactionCount)
    {
        cout << "  [!] Invalid bill number. Please choose between 1 and "
             << transactionCount << ".\n";
        return;
    }

    printStoredBill(billNo - 1);
}

/* ============================================================================
   SECTION 12 : ADMIN PANEL - LOGIN, INVENTORY AND COUPON MANAGEMENT
   ============================================================================ */

bool adminLogin()
{
    char user[PERSON_LEN];
    char pass[PERSON_LEN];

    cout << "\n  ======================== ADMIN LOGIN ========================\n";
    cout << "  Demo credentials -> Username: admin | Password: admin123\n";
    printDivider('-', 60);

    for (int attempt = 1; attempt <= 3 && !g_inputEnded; attempt++)
    {
        cout << "  Attempt " << attempt << " of 3\n";

        if (!readText("  Username: ", user, PERSON_LEN))
        {
            return false;
        }
        trimText(user);

        if (!readText("  Password: ", pass, PERSON_LEN))
        {
            return false;
        }
        trimText(pass);

        if (equalText(user, ADMIN_USER) && equalText(pass, ADMIN_PASS))
        {
            cout << "  [OK] Login successful. Welcome, Administrator!\n";
            return true;
        }

        cout << "  [X] Invalid username or password.";
        if (attempt < 3)
        {
            cout << " Attempts remaining: " << (3 - attempt);
        }
        cout << "\n";
    }

    cout << "  Access denied. Returning to main menu.\n";
    return false;
}

void restockProduct()
{
    cout << "\n  ------------------------ RESTOCK PRODUCT ------------------------\n";
    printProductCatalog(true);

    if (productCount == 0)
    {
        return;
    }

    int productNo = readInt("\n  Enter product number to restock (0 to cancel): ");
    if (productNo == 0 || g_inputEnded)
    {
        return;
    }
    if (productNo < 1 || productNo > productCount)
    {
        cout << "  [!] Invalid product number.\n";
        return;
    }

    int id = productNo - 1;
    int qty = readInt("  Enter quantity to add to stock: ");
    if (g_inputEnded)
    {
        return;
    }
    if (qty <= 0)
    {
        cout << "  [!] Quantity must be at least 1. No changes were made.\n";
        return;
    }

    productStock[id] = productStock[id] + qty;
    cout << "  [OK] " << productName[id] << " stock updated. New stock: "
         << productStock[id] << "\n";
}

void changeProductPrice()
{
    cout << "\n  ---------------------- CHANGE PRODUCT PRICE ----------------------\n";
    printProductCatalog(true);

    if (productCount == 0)
    {
        return;
    }

    int productNo = readInt("\n  Enter product number to change price (0 to cancel): ");
    if (productNo == 0 || g_inputEnded)
    {
        return;
    }
    if (productNo < 1 || productNo > productCount)
    {
        cout << "  [!] Invalid product number.\n";
        return;
    }

    int id = productNo - 1;
    double oldPrice = productPrice[id];
    double newPrice = readAmountInput("  Enter new selling price (Rs.): ");
    if (g_inputEnded)
    {
        return;
    }
    if (newPrice <= 0.0)
    {
        cout << "  [!] Price must be greater than 0. No changes were made.\n";
        return;
    }

    newPrice = roundTo2(newPrice);
    productPrice[id] = newPrice;
    cout << "  [OK] " << productName[id] << " price changed from ";
    printMoney(oldPrice);
    cout << " to ";
    printMoney(newPrice);
    cout << "\n";
}

void addNewProduct()
{
    cout << "\n  ------------------------ ADD NEW PRODUCT ------------------------\n";

    if (productCount >= MAX_PRODUCTS)
    {
        cout << "  [X] Product catalog is full (" << MAX_PRODUCTS << " products max).\n";
        return;
    }

    char input[INPUT_LEN];
    char newName[NAME_LEN];

    while (!g_inputEnded)
    {
        if (!readText("  Product name (max 30 characters, 0 to cancel): ",
                      input, INPUT_LEN))
        {
            return;
        }
        trimText(input);

        if (equalText(input, "0"))
        {
            return;
        }
        if (input[0] == '\0')
        {
            cout << "  [!] Product name cannot be empty.\n";
            continue;
        }
        if (textLength(input) > NAME_LEN - 2)
        {
            cout << "  [!] Name is too long. Use at most " << (NAME_LEN - 2)
                 << " characters.\n";
            continue;
        }
        if (findProductExact(input) >= 0)
        {
            cout << "  [!] A product with this name already exists.\n";
            continue;
        }
        copyText(newName, NAME_LEN, input);
        break;
    }

    if (g_inputEnded)
    {
        return;
    }

    double price = 0.0;
    while (!g_inputEnded)
    {
        price = readAmountInput("  Selling price (Rs.): ");
        if (price > 0.0)
        {
            break;
        }
        cout << "  [!] Price must be greater than 0.\n";
    }

    if (g_inputEnded)
    {
        return;
    }

    int stock = readInt("  Opening stock quantity: ");
    if (g_inputEnded)
    {
        return;
    }

    price = roundTo2(price);
    copyText(productName[productCount], NAME_LEN, newName);
    productPrice[productCount] = price;
    productStock[productCount] = stock;
    productCount++;

    cout << "  [OK] Product added: " << newName;
    cout << " | Price: ";
    printMoney(price);
    cout << " | Stock: " << stock << "\n";
}

void addNewCoupon()
{
    cout << "\n  ------------------------ ADD NEW COUPON ------------------------\n";

    if (couponCount >= MAX_COUPONS)
    {
        cout << "  [X] Coupon database is full (" << MAX_COUPONS << " coupons max).\n";
        return;
    }

    char input[INPUT_LEN];
    char code[CODE_LEN];

    while (!g_inputEnded)
    {
        if (!readText("  Coupon code (4-12 letters/digits, 0 to cancel): ",
                      input, INPUT_LEN))
        {
            return;
        }
        trimText(input);

        if (equalText(input, "0"))
        {
            return;
        }
        if (textLength(input) < 4 || textLength(input) > 12)
        {
            cout << "  [!] Code must be 4 to 12 characters long.\n";
            continue;
        }
        if (!isAlphaNumericText(input))
        {
            cout << "  [!] Code may contain only letters and digits.\n";
            continue;
        }
        copyText(code, CODE_LEN, input);
        toUpperText(code);
        if (findCoupon(code) >= 0)
        {
            cout << "  [!] Coupon code " << code << " already exists.\n";
            continue;
        }
        break;
    }

    if (g_inputEnded)
    {
        return;
    }

    int type = 0;
    while (!g_inputEnded)
    {
        type = readInt("  Coupon type (1 = Percentage off, 2 = Flat Rs. off, 0 = cancel): ");
        if (type == 0)
        {
            cout << "  Add coupon cancelled.\n";
            return;
        }
        if (type == 1 || type == 2)
        {
            break;
        }
        cout << "  [!] Please enter 1 or 2.\n";
    }

    if (g_inputEnded)
    {
        return;
    }

    double value = 0.0;
    if (type == 1)
    {
        while (!g_inputEnded)
        {
            value = readAmountInput("  Discount percentage (1 to 90): ");
            if (value > 0.0 && value <= 90.0)
            {
                break;
            }
            cout << "  [!] Percentage must be greater than 0 and at most 90.\n";
        }
    }
    else
    {
        while (!g_inputEnded)
        {
            value = readAmountInput("  Flat discount amount (Rs.): ");
            if (value > 0.0)
            {
                break;
            }
            cout << "  [!] Discount amount must be greater than 0.\n";
        }
    }

    if (g_inputEnded)
    {
        return;
    }

    double minBill = readAmountInput("  Minimum bill before discounts (0 for no minimum): ");
    if (g_inputEnded)
    {
        return;
    }

    copyText(couponCode[couponCount], CODE_LEN, code);
    couponType[couponCount] = type;
    couponValue[couponCount] = roundTo2(value);
    couponMinBill[couponCount] = roundTo2(minBill);
    couponActive[couponCount] = true;
    couponUsed[couponCount] = false;
    couponCount++;

    cout << "  [OK] Coupon " << code << " added successfully.\n";
}

void toggleCoupon()
{
    cout << "\n  ------------------ ACTIVATE / DEACTIVATE COUPON ------------------\n";
    printCouponList(true);

    if (couponCount == 0)
    {
        return;
    }

    int couponNo = readInt("\n  Enter coupon number to activate/deactivate (0 to cancel): ");
    if (couponNo == 0 || g_inputEnded)
    {
        return;
    }
    if (couponNo < 1 || couponNo > couponCount)
    {
        cout << "  [!] Invalid coupon number.\n";
        return;
    }

    int index = couponNo - 1;
    couponActive[index] = !couponActive[index];

    cout << "  [OK] Coupon " << couponCode[index] << " is now ";
    if (couponActive[index])
    {
        cout << "ACTIVE.\n";
    }
    else
    {
        cout << "INACTIVE.\n";
    }
}

void resetCoupon()
{
    cout << "\n  ------------------------- RESET USED COUPON -------------------------\n";
    printCouponList(true);

    if (couponCount == 0)
    {
        return;
    }

    int couponNo = readInt("\n  Enter coupon number to reset (0 to cancel): ");
    if (couponNo == 0 || g_inputEnded)
    {
        return;
    }
    if (couponNo < 1 || couponNo > couponCount)
    {
        cout << "  [!] Invalid coupon number.\n";
        return;
    }

    int index = couponNo - 1;
    if (!couponUsed[index])
    {
        cout << "  Coupon " << couponCode[index]
             << " has not been used, so no reset is needed.\n";
        return;
    }

    couponUsed[index] = false;
    cout << "  [OK] Coupon " << couponCode[index] << " is available for use again.\n";
}

void manageCoupons()
{
    while (!g_inputEnded)
    {
        cout << "\n  ======================= COUPON MANAGEMENT =======================\n";
        cout << "    1. View All Coupons\n";
        cout << "    2. Add New Coupon\n";
        cout << "    3. Activate / Deactivate a Coupon\n";
        cout << "    4. Reset a Used Coupon\n";
        cout << "    0. Back to Admin Panel\n";

        int choice = readInt("  Choose an option: ");
        if (g_inputEnded)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                printCouponList(true);
                break;

            case 2:
                addNewCoupon();
                break;

            case 3:
                toggleCoupon();
                break;

            case 4:
                resetCoupon();
                break;

            case 0:
                return;

            default:
                cout << "  [!] Invalid option. Please choose 0 to 4.\n";
                break;
        }
    }
}

void adminPanel()
{
    if (!adminLogin())
    {
        return;
    }

    while (!g_inputEnded)
    {
        cout << "\n  ========================= ADMIN PANEL =========================\n";
        cout << "    1. View Daily Sales Report (All Bills)\n";
        cout << "    2. View Sales Summary & Best Seller\n";
        cout << "    3. View Complete Bill by Bill Number\n";
        cout << "    4. View Product Inventory\n";
        cout << "    5. Restock a Product\n";
        cout << "    6. Change a Product Price\n";
        cout << "    7. Add New Product\n";
        cout << "    8. Manage Coupons\n";
        cout << "    0. Logout & Back to Main Menu\n";
        printDivider('-', 61);

        int choice = readInt("  Choose an option: ");
        if (g_inputEnded)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                viewSalesReport();
                break;

            case 2:
                showSalesSummary();
                break;

            case 3:
                viewBillDetails();
                break;

            case 4:
                cout << "\n  ------------------------ PRODUCT INVENTORY ------------------------\n";
                printProductCatalog(true);
                break;

            case 5:
                restockProduct();
                break;

            case 6:
                changeProductPrice();
                break;

            case 7:
                addNewProduct();
                break;

            case 8:
                manageCoupons();
                break;

            case 0:
                cout << "  Logged out. Returning to main menu...\n";
                return;

            default:
                cout << "  [!] Invalid option. Please choose 0 to 8.\n";
                break;
        }
    }
}

/* ============================================================================
   SECTION 13 : PUBLIC CATALOG, HELP AND MAIN MENU
   ============================================================================ */

void viewCatalogAndOffers()
{
    cout << "\n  ========================== PRODUCT CATALOG ==========================\n";
    printProductCatalog(false);

    cout << "\n  ========================== COUPONS & OFFERS ==========================\n";
    printCouponList(false);

    cout << "\n  Membership offer : Members get 15% off the bill (after tax).\n";
    cout << "  Coupon offer     : A valid coupon gives an extra discount on top of membership.\n";
    cout << "  Sales tax        : 18% is added to the item subtotal on every bill.\n";
    cout << "  Coupon rules     : Each coupon can be used only once per session and must\n";
    cout << "                     meet its minimum bill requirement (before discounts).\n";
}

void showHelp()
{
    printDivider('=', 66);
    printCentered("HELP / USER GUIDE", 66);
    printDivider('=', 66);
    cout << "  CASHIER DESK\n";
    cout << "    1. Select 'Cashier Desk' from the main menu and enter the cashier name.\n";
    cout << "    2. Enter the customer name (or press Enter for Walk-in Customer).\n";
    cout << "    3. Choose 'Add Item by Name' and type an item name, for example:\n";
    cout << "       'Milk' or 'milk pack' or 'rice'. Full or partial names both work.\n";
    cout << "       If several products match, you can pick one from the list.\n";
    cout << "    4. Enter the quantity. Stock is checked automatically.\n";
    cout << "    5. Use 'View Cart' to see items and running totals.\n";
    cout << "    6. Use 'Remove / Reduce Item in Cart' to remove a full line or a few units.\n";
    cout << "    7. Choose 'Checkout & Print Receipt'.\n";
    cout << "       - Answer whether the customer is a member (15% discount).\n";
    cout << "       - Enter a coupon code if the customer has one (up to 3 attempts).\n";
    cout << "       - Pay by Cash or Card. The receipt is printed automatically.\n";
    cout << "\n  BILL CALCULATION\n";
    cout << "    Subtotal -> +18% Sales Tax -> Bill before Discounts\n";
    cout << "    -> -15% Membership Discount (if member)\n";
    cout << "    -> -Coupon Discount (if valid coupon) -> TOTAL PAYABLE\n";
    cout << "\n  DEMO COUPONS (each one can be used once per session)\n";
    cout << "    SAVE10   : 10% off, no minimum bill\n";
    cout << "    SAVE20   : 20% off, minimum bill Rs. 3,000\n";
    cout << "    MEGA25   : 25% off, minimum bill Rs. 6,000\n";
    cout << "    FLAT500  : Rs. 500 off, minimum bill Rs. 2,500\n";
    cout << "    FLAT1000 : Rs. 1,000 off, minimum bill Rs. 5,000\n";
    cout << "    EID15    : 15% off, minimum bill Rs. 1,500\n";
    cout << "\n  ADMIN PANEL\n";
    cout << "    Login     : username 'admin' | password 'admin123'\n";
    cout << "    Features  : daily sales report, sales summary and best seller, view any\n";
    cout << "                complete bill, view inventory, restock, change price, add\n";
    cout << "                product, and add/activate/deactivate/reset coupons.\n";
    cout << "\n  IMPORTANT\n";
    cout << "    Data is stored in arrays in memory for the current session only.\n";
    cout << "    Closing the program resets products, coupons, stock and sales.\n";
    printDivider('=', 66);
}

void showMainMenu()
{
    cout << "\n";
    printDivider('=', 66);
    printCentered(STORE_NAME, 66);
    printCentered("Supermarket Billing System", 66);
    printDivider('=', 66);
    cout << "    1. Cashier Desk   - Create a New Bill\n";
    cout << "    2. Admin Panel    - Sales Report, Inventory & Coupons\n";
    cout << "    3. Product Catalog & Offers\n";
    cout << "    4. Help / User Guide\n";
    cout << "    0. Exit Program\n";
    printDivider('-', 66);
}

void initializeSystem()
{
    productCount = 0;
    cartCount = 0;
    couponCount = 0;
    transactionCount = 0;
    g_inputEnded = false;

    initializeProducts();
    initializeCoupons();
}

int main()
{
    initializeSystem();

    bool running = true;
    while (running && !g_inputEnded)
    {
        showMainMenu();
        int choice = readInt("  Enter your choice: ");
        if (g_inputEnded)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                cashierDesk();
                break;

            case 2:
                adminPanel();
                break;

            case 3:
                viewCatalogAndOffers();
                break;

            case 4:
                showHelp();
                break;

            case 0:
                running = false;
                break;

            default:
                cout << "  [!] Invalid choice. Please enter a number from 0 to 4.\n";
                break;
        }
    }

    cout << "\n";
    printDivider('=', 66);
    printCentered("Thank you for using the SmartMart Billing System. Goodbye!", 66);
    printDivider('=', 66);
    return 0;
}
