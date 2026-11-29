# Smart-Billing-Inventory-System

## Terminal Command
1) gcc -Wall -Wextra -std=c11 smart_billing.c -o smart_billing
2) ./smart_billing

## Sample Output
====================================================
      SMART BILLING & INVENTORY SYSTEM (C)
====================================================

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 1

--- Add New Product ---
Enter Product Code: 101
Enter Product Name: Wireless Mouse
Enter Unit Price: 650.00
Enter Initial Stock Quantity: 20
Product added successfully!

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 1

--- Add New Product ---
Enter Product Code: 102
Enter Product Name: Mechanical Keyboard
Enter Unit Price: 2200.00
Enter Initial Stock Quantity: 10
Product added successfully!

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 2

Code     Product Name              Price        Stock     
------------------------------------------------------------
101      Wireless Mouse            650.00       20        
102      Mechanical Keyboard       2200.00      10        

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 3

Search by:
1. Product Code
2. Product Name
Enter choice: 1
Enter Product Code: 102

Product Found:
  Code  : 102
  Name  : Mechanical Keyboard
  Price : 2200.00
  Stock : 10

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 4

Enter Product Code to update: 101
Updating 'Wireless Mouse' (Current Price: 650.00, Current Stock: 20)
1. Update Stock (Add / Set)
2. Update Price
3. Update Both
Enter choice: 1
Enter new stock quantity: 25
Product updated successfully!

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 5

--- New Customer Bill ---
Enter Product Code (or 0 to finish billing): 101
Enter quantity for 'Wireless Mouse' (Available: 25): 2
Added 2 x Wireless Mouse to bill.
Enter Product Code (or 0 to finish billing): 102
Enter quantity for 'Mechanical Keyboard' (Available: 10): 1
Added 1 x Mechanical Keyboard to bill.
Enter Product Code (or 0 to finish billing): 0

============================================================
                         INVOICE
============================================================
Code     Item                   Qty    Price      Total     
------------------------------------------------------------
101      Wireless Mouse         2      650.00     1300.00   
102      Mechanical Keyboard    1      2200.00    2200.00   
------------------------------------------------------------
Subtotal               :    3500.00
Discount (10%)         :     350.00
GST (18%)              :     567.00
------------------------------------------------------------
Grand Total            :    3717.00
============================================================

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 2

Code     Product Name              Price        Stock     
------------------------------------------------------------
101      Wireless Mouse            650.00       23        
102      Mechanical Keyboard       2200.00      9         

--- MAIN MENU ---
1. Add Product
2. Display Inventory
3. Display Inventory
3. Search Product (by Code or Name)
4. Update Product (Stock / Price)
5. Generate Customer Bill
6. Exit
Enter your choice: 6
Exiting system and freeing memory...
