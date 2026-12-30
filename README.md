# Super Mart — Smart Billing System

**Course:** Introduction to Computing — Lab Project (Fall 2026, A-7)  
**Group No.:** 4  
**Project Topic:** Super Market Billing System  
**Group Members:** Dawer Imran (Project Lead), Hussain Ali (System Designer), Hassan Ali (Programmer), Riyan Ahmed (Tester)

A complete console-based Point of Sale (POS) and store management system with two separate, login-protected panels:

- **Cashier Panel** — billing counter with live bill header, stock checks, discounts, payment handling, receipt printing and shift summary.
- **Admin Panel** — store control center with live sales dashboard, transaction history, product reports, inventory restocking, new product creation, coupon management and receipt search.

---

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Complete project source code (single file, everything inside `main`) |
| `README.md` | Project guide, login details, features, formulas and demo walkthrough |

---

## Strict Limitations Followed

- **Only header used:** `<iostream>`
- **Only data types used:** `int`, `double`, `char`, `bool`, and arrays
- **No user-defined functions**, no classes, no structs, no `std::string`, no vectors, no extra libraries
- **Loops used:** `for`, `while`, and `do-while`
- **Decisions used:** `if-else` and `switch`
- Manual character-array parsing is used for numbers, item names and coupon codes, so even wrong input cannot break the input stream
- Currency is formatted with two decimal places using only `cout` stream settings (`ios::fixed` + `precision(2)`), not `<iomanip>`

---

## How to Compile and Run

With MinGW / g++:

```bash
g++ main.cpp -o supermarket.exe
supermarket.exe
```

Or open `main.cpp` in Dev-C++, Code::Blocks, or Visual Studio and run it.

---

## Login Details

| Panel | PIN | Attempts |
|---|---:|---|
| Cashier Login | `1234` | 3 attempts, then returns to Main Portal |
| Admin Login | `2468` | 3 attempts, then returns to Main Portal |

Both logins are accessed from the opening **Main Access Portal** (Cashier = `1`, Admin = `2`, Exit = `0`).

---

## Main Features (Beyond the Project Plan)

1. **Two separate panels** — Cashier and Admin each have their own login, dashboard and menu.
2. **Live headers** — the Cashier header updates with current bill items, lines and subtotal; the Admin header updates with bills, items sold, revenue, low-stock alerts and available coupons.
3. **Item-name billing** — cashier types the item name (case-insensitive, e.g. `rice`, `Rice`, `RICE`); price is fetched from the pre-stored catalogue.
4. **Stock / inventory control** — every product has a running stock. Adding, editing or merging quantities cannot exceed available stock. Low stock and out-of-stock warnings are shown in the catalogue.
5. **Automatic stock deduction** — stock is reduced only when a bill is successfully paid, and the product-wise sales report is updated.
6. **Remove item and change quantity** — cashier can remove an entire item or change its quantity (`0` removes it).
7. **Void bill** — clears the current cart after confirmation.
8. **Logout protection** — if the cashier tries to logout with items still in the bill, a warning asks whether to discard the bill or stay.
9. **18% tax and 15% membership discount** — automatically calculated and shown step by step.
10. **Coupon validation engine** — checks 6-digit format, existence, single-use status and minimum subtotal, with clear reasons for rejection and retry support.
11. **Payment methods** — Cash (with cash-received validation and change calculation), Debit/Credit Card, and Mobile Wallet.
12. **Professional receipt** — item table, subtotal, tax, gross total, membership discount, coupon discount, amount payable, payment details, change and total savings.
13. **Daily Sales Dashboard** — bills, items sold, gross sales, tax, discounts, net revenue, average bill, payment-method breakdown, member/coupon bills and best seller.
14. **Transaction History** — complete summary of every receipt, including payment and cash/change details.
15. **Product Sales & Stock Report** — price, stock, units sold, sales value and low/out-of-stock tags per product.
16. **Inventory Management** — restock existing products or add brand-new products with validation; new products immediately appear in the Cashier Panel.
17. **Coupon Management** — view all coupons and their status, or create new single-use coupons (code, percentage and minimum subtotal).
18. **Receipt Search** — admin can enter a receipt number (e.g. `1001`) and view that transaction instantly.
19. **Cashier Shift Summary** — bills processed, items sold, revenue, average bill, payment counts and open bill lines.

---

## Cashier Panel Menu

| Option | Action |
|---:|---|
| 1 | Show Price List & Stock |
| 2 | Add Item to Bill |
| 3 | Remove Item from Bill |
| 4 | Change Item Quantity |
| 5 | View Current Bill (item table + estimated tax and total) |
| 6 | Checkout & Print Receipt |
| 7 | Cancel / Void Current Bill |
| 8 | Cashier Shift Summary |
| 0 | Logout to Main Portal |

---

## Admin Control Panel Menu

| Option | Action |
|---:|---|
| 1 | Sales Dashboard |
| 2 | Transaction History |
| 3 | Product Sales & Stock Report |
| 4 | Inventory Management → Restock Existing Product / Add New Product |
| 5 | Coupon Management → View Coupons / Create New Coupon |
| 6 | Search Receipt by Number |
| 0 | Logout to Main Portal |

---

## Pre-Stored Product Catalogue & Opening Stock

| # | Item | Price (Rs.) | Opening Stock |
|---:|---|---:|---:|
| 1 | Rice | 350.00 | 40 |
| 2 | Sugar | 120.50 | 50 |
| 3 | Milk | 180.00 | 35 |
| 4 | Bread | 90.00 | 30 |
| 5 | Eggs | 240.00 | 60 |
| 6 | Tea | 420.00 | 25 |
| 7 | CookingOil | 560.00 | 20 |
| 8 | Flour | 210.00 | 40 |
| 9 | Salt | 45.00 | 80 |
| 10 | Soap | 130.00 | 45 |

- Catalogue capacity: **20 products** (10 pre-stored + up to 10 added by admin).
- Low-stock limit: **10 units or less** triggers a `[LOW STOCK]` warning; `0` triggers `[OUT OF STOCK]`.
- Quantity per item per bill: **1–200**.
- New products added by admin: single-word name (1–15 characters), price from Rs. 0.01 to Rs. 100,000.00 (up to 2 decimals), opening stock 0–9999.

---

## Pre-Stored Coupons

| Coupon Code | Discount | Minimum Subtotal (Rs.) | Status |
|---:|---:|---:|---|
| `100101` | 5% | 0 | Available |
| `100102` | 10% | 1,000 | Available |
| `100103` | 15% | 2,000 | Available |
| `100104` | 20% | 3,000 | Available |
| `100105` | 25% | 5,000 | Available |

- Every coupon is **single-use per day** (per program run).
- Enter `0` at the coupon prompt to skip the coupon.
- Admin can create up to **20 coupons total** in a run. New codes must be exactly 6 digits and cannot start with `0`; discount 1–50%; minimum subtotal 0–1,000,000 (whole rupees).

### Coupon Validation Steps

1. Must be exactly 6 digits (numeric only).
2. Must exist in the coupon list.
3. Must not have been used earlier today.
4. Current item subtotal must meet the coupon's minimum subtotal.
5. If valid, the discount is calculated on the amount remaining after membership discount.

---

## Billing Calculation Order

```
Subtotal            = sum of (item price x quantity)
Tax (18%)           = Subtotal x 18%              (rounded to 2 decimals)
Gross Total         = Subtotal + Tax
Membership Discount = Gross Total x 15%           (only if customer is a member; rounded)
Amount after Member = Gross Total - Membership Discount
Coupon Discount     = Amount after Member x Coupon %   (if valid coupon; rounded)
AMOUNT PAYABLE      = Amount after Member - Coupon Discount
```

- Coupon minimum subtotal is checked against the **item Subtotal** (before tax/discounts).
- A customer may use **both** membership and a coupon; the coupon is applied after the membership discount.
- `Total Savings = Membership Discount + Coupon Discount`.

### Worked Example

Customer buys **2 Rice** and **3 Milk**, is a **member**, uses coupon **`100102` (10%)**, and pays **Rs. 1500 cash**:

```
Subtotal               = 2 x 350 + 3 x 180     = Rs. 1240.00
Tax (18%)              = 1240 x 0.18           = Rs.  223.20
Gross Total            = 1240 + 223.20         = Rs. 1463.20
Membership (15%)       = 1463.20 x 0.15        = Rs.  219.48
After Membership       = 1463.20 - 219.48      = Rs. 1243.72
Coupon 100102 (10%)    = 1243.72 x 0.10        = Rs.  124.37   (124.372 rounded)
AMOUNT PAYABLE         = 1243.72 - 124.37      = Rs. 1119.35
Total Savings          = 219.48 + 124.37       = Rs.  343.85
Cash Received          = Rs. 1500.00
Change Returned        = 1500.00 - 1119.35     = Rs.  380.65
```

This exact scenario is built into the quick demo below.

---

## Quick Demo (Copy-Paste Friendly)

```text
1
1234
2
Rice
2
2
Milk
3
5
6
y
100102
1
1500
0
2
2468
1
2
0
0
```

What happens:

1. `1` → Cashier portal.
2. `1234` → Cashier login.
3. `2` → Add item; `Rice`, `2`; `2` → Add item; `Milk`, `3`.
4. `5` → View current bill preview.
5. `6` → Checkout; membership `y`; coupon `100102`; payment `1` (Cash); cash received `1500`.
   - Receipt shows Amount Payable **Rs. 1119.35**, Change **Rs. 380.65**, Savings **Rs. 343.85**.
6. `0` → Logout cashier (bill is already empty).
7. `2` → Admin portal; `2468` → Admin PIN.
8. `1` → Sales Dashboard; `2` → Transaction History (Receipt #1001).
9. `0` → Logout admin.
10. `0` → Exit system.

### Other Things to Try

- Enter a wrong PIN three times → login returns to Main Portal.
- Try adding `Soap` quantity `50` (only 45 in stock) → stock check rejects it.
- Sell all 45 Soap units, then try adding Soap → `[OUT OF STOCK]` and admin dashboard shows low-stock alert.
- Admin → `4` → `1` → restock `Soap`; then sell it from Cashier Panel.
- Admin → `4` → `2` → add a new product (e.g. `Chocolate`, price `150.75`, stock `25`); sell it as cashier.
- Admin → `5` → `1` → create coupon `777777`, 30%, min subtotal `1500`; then use it on a bill with subtotal ≥ 1500.
- During checkout, enter invalid coupon attempts (`12345`, `999999`, an already-used coupon) → clear rejection messages and retry.
- Pay by card (`2`) or mobile wallet (`3`) → receipt and dashboard payment breakdown update.
- Add items and choose `7` to void the bill, or choose `0` to logout and see the discard warning.
- Admin → `6` → search receipt `1001`.

---

## Technical Limits / Assumptions

- The "day" lasts for one run of the program. Restarting resets sales records, product catalogue changes, coupons and stock to initial values.
- Up to **100 receipts** can be recorded in one run.
- Up to **20 products** and **20 coupons**; a bill can have up to **50 distinct item lines**.
- Stock is deducted only at successful checkout; removing or voiding a bill does not affect stock.
- Coupons become used at the moment a valid coupon is accepted during checkout.
- Admin product/coupon changes are stored in arrays in memory (no file handling is used, as only `<iostream>` is permitted).
- Tax rate (18%) and membership rate (15%) are fixed as per the project plan.
- All item names are single words without spaces (e.g. `CookingOil`).
