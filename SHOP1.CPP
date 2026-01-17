#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

#define MAX 100

char itemName[MAX][30], brandName[MAX][30], itemUnit[MAX][10];
int itemQty[MAX], unitPrice[MAX], itemTotal[MAX], itemShopID[MAX];
float productCGST[MAX], productSGST[MAX], productDiscount[MAX];
int count = 0;

// Grocery Items
const char* groceryItems[] = { "Rice-kG", "Sugar-KG", "Oil-L", "Salt-g", "Tea-g" };
int groceryPrices[] = { 60, 40, 120, 20, 200 };
const char* groceryBrands[][4] = {
    {"IndiaGate", "Dawat", "LalQilla", "Fortune"},
    {"Madhur", "Dhampure", "24Mantra", "Catch"},
    {"Fortune", "Saffola", "Dhara", "NatureFresh"},
    {"Tata", "Aashirvaad", "Catch", "Everest"},
    {"TataTea", "RedLabel", "WaghBakri", "Society"}
};
const char* groceryUnits[] = { "kg", "kg", "liter", "g", "g" };

// Utensil Items
const char* utensilItems[] = {"Plate", "Spoon", "Cooker", "Pan", "Glass", "Crockery"};
int utensilPrices[] = {100, 50, 1200, 500, 80, 250};
const char* utensilBrands[][4] = {
    {"Milton", "Cello", "Pigeon", "Signoraware"},
    {"Prestige", "Butterfly", "Hawkins", "LaOpala"},
    {"Hawkins", "Prestige", "Pigeon", "Butterfly"},
    {"Borosil", "Wonderchef", "Prestige", "Hawkins"},
    {"Signoraware", "Pigeon", "Milton", "LaOpala"},
    {"Borosil", "LaOpala", "Cello", "Pigeon"}
};
const char* utensilUnits[] = {"pcs", "pcs", "pcs", "pcs", "pcs", "pcs"};
//crokery 
const char* crockeryItems[] = {"Cup", "Dinner Set", "Dish", "Bowl", "Jug"};
int crockeryPrices[] = {1000, 3000, 1800, 1500, 2000}; // wholesale (12 pcs/set)
const char* crockeryBrands[][4] = {
    {"LaOpala", "Borosil", "Corelle", "Treo"},
    {"LaOpala", "Milton", "Cello", "Nayasa"},
    {"Borosil", "Treo", "Cello", "LaOpala"},
    {"Milton", "Treo", "Cello", "Nayasa"},
    {"Borosil", "LaOpala", "Cello", "Nayasa"}
};
float crockeryDiscounts[][4] = {
    {5, 6, 4, 5},
    {7, 5, 6, 4},
    {6, 5, 5, 4},
    {5, 6, 4, 5},
    {7, 5, 6, 4}
};
const char* crockeryUnits[] = {"dozen", "set", "dozen", "dozen", "dozen"};

int totalCrockeryQty = 0; // to track for wholesale logic

// Electronic Items
const char* electronicItems[] = { "TV", "Fridge", "Fan", "MicroWave", "Camera" };
int electronicPrices[] = {25000, 30000, 1500, 20000, 15000};
const char* electronicBrands[][4] = {
    {"Sony", "Samsung", "TCL", "Panasonic"},
    {"Whirlpool", "LG", "Samsung", "Haier"},
    {"Usha", "Crompton", "Bajaj", "Orient"},
    {"panasonic", "IFB", "LG", "Samsung"},
    {"Canon", "Nikon", "Sony", "Fujifilm"}
};
const char* electronicUnits[] = {"pcs", "pcs", "pcs", "pcs", "pcs"};

// Cloth Items
const char* clothItems[] = { "T-shirt", "Pant", "Shirt", "Jacket", "Kurta" };
int clothPrices[] = {500, 800, 600, 1200, 700};
const char* clothBrands[][4] = {
    {"Nike", "Puma", "Levis", "Zara"},
    {"PeterEngland", "Levis", "Mufti", "Zara"},
    {"Arrow", "Raymond", "UCB", "H&M"},
    {"Woodland", "MonteCarlo", "Zara", "Levis"},
    {"Manyavar", "FabIndia", "Biba", "Zara"}
};
const char* clothUnits[] = {"pcs", "pcs", "pcs", "pcs", "pcs"};
float clothDiscounts[] = {5, 7, 6, 4, 8}; // default for each item (you can use per brand too)


void addItem(const char item[], const char brand[], int qty, int price, float cgst, float sgst, float discountPercent, int shopID, const char unit[]) {
    strcpy(itemName[count], item);
    strcpy(brandName[count], brand);
    strcpy(itemUnit[count], unit);
    itemQty[count] = qty;
    unitPrice[count] = price;
    itemTotal[count] = qty * price;
    productCGST[count] = cgst;
    productSGST[count] = sgst;
    productDiscount[count] = discountPercent;
    itemShopID[count] = shopID;
    count++;
}

void showBill(int shopID = -1);
void handleCrockery(float cgst, float sgst, int shopID) {
    int subChoice;
    do {
        cout << "\n--- Crockery Menu ---\n";
        cout << "1. Cup (12 pcs) - Rs. 120\n";
        cout << "2. Dinner Set (1 set) - Rs. 1500\n";
        cout << "3. Dish (12 pcs) - Rs. 300\n";
        cout << "4. Glass Set (1 set) - Rs. 400\n";
        cout << "5. Bowl Set (1 set) - Rs. 350\n";
        cout << "6. Show Crockery Bill \n";
        cout << "7. Back to Utensil Menu\n";
        cout << "\n\nEnter your choice: ";
        cin >> subChoice;

        switch (subChoice) {
            case 1:
                addItem("Cup", "LaOpala", 12, 120, cgst, sgst, 15, shopID, "pcs");
                break;
            case 2:
                addItem("Dinner Set", "LaOpala", 1, 1500, cgst, sgst, 10, shopID, "set");
                break;
            case 3:
                addItem("Dish", "Cello", 12, 300, cgst, sgst, 10, shopID, "pcs");
                break;
            case 4:
                addItem("Glass Set", "Cello", 1, 400, cgst, sgst, 12, shopID, "set");
                break;
            case 5:
                addItem("Bowl Set", "LaOpala", 1, 350, cgst, sgst, 12, shopID, "set");
                break;
            case 6:
                showBill(shopID); // Show bill for Utensil + Crockery
                break;
            case 7:
                return; // Back to utensil shop menu
            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (subChoice != 7);
}


void payment(float finalAmount) {
    float paidAmount = 0.0;
    float cashPaid = 0.0;

    while (paidAmount < finalAmount) {
        int method;
        float currentPayment;
        float remaining = finalAmount - paidAmount;

        cout << "\nRemaining amount to be paid: Rs. " << remaining << "\n";
        cout << "Select Payment Method:\n";
        cout << "1. Credit Card\n2. Debit Card\n3. UPI\n4. Cash\nEnter choice: ";
        cin >> method;

        cout << "Enter amount to pay with this method: Rs. ";
        cin >> currentPayment;

        if (currentPayment <= 0) {
            cout << "Invalid amount! Please enter a valid positive amount.\n";
            continue;
        }

        if (method == 4) { // Cash
            if (currentPayment >= remaining) {
                float change = currentPayment - remaining;
                cashPaid += remaining;
                paidAmount += remaining;
                if (change > 0) {
                    cout << "Paid Rs. " << remaining << " by Cash.\n";
                    cout << "Change to return: Rs. " << change << "\n";
                } else {
                    cout << "Paid Rs. " << currentPayment << " by Cash.\n";
                }
                break;
            } else {
                paidAmount += currentPayment;
                cashPaid += currentPayment;
                cout << "Paid Rs. " << currentPayment << " by Cash.\n";
            }
        }
        else { // UPI, Card
            if (currentPayment > remaining) {
                cout << "You cannot pay more than the remaining amount using this method!\n";
                continue;
            }

            switch (method) {
                case 1: {
                    char card[20];
                    cout << "Enter Credit Card Number: ";
                    cin >> card;
                    cout << "Paid Rs. " << currentPayment << " using Credit Card ending in: " << (card + strlen(card) - 4) << "\n";
                    break;
                }
                case 2: {
                    char card[20], expMonth[3], expYear[5], cvv[4], pin[6];
                    cout << "Enter Debit Card Number: ";
                    cin >> card;
                    cout << "Enter Expiry Month (MM): ";
                    cin >> expMonth;
                    cout << "Enter Expiry Year (YYYY): ";
                    cin >> expYear;
                    cout << "Enter CVV: ";
                    cin >> cvv;
                    cout << "Enter PIN: ";
                    cin >> pin;
                    cout << "Paid Rs. " << currentPayment << " using Debit Card ending in: " << (card + strlen(card) - 4) << "\n";
                    break;
                }
                case 3: {
                    char utr[20];
                    cout << "[SCANNING QR CODE] 📱\nPlease scan and pay using your UPI app.\nEnter UTR ID after payment: ";
                    cin >> utr;
                    cout << "Paid Rs. " << currentPayment << " via UPI. UTR ID: " << utr << "\n";
                    break;
                }
                default:
                    cout << "Invalid payment method!\n";
                    continue;
            }

            paidAmount += currentPayment;
        }
    }

    cout << "\n✅ Total amount of Rs. " << finalAmount << " paid successfully!\n";
}


void showBill(int shopID){
    float baseTotal = 0, totalCGST = 0, totalSGST = 0, totalDiscount = 0;
    int shownItems = 0;

    cout << "\n\n================ BILL ================\n";
    cout << left << setw(6) << "S.No" << setw(13) << "Item" << setw(13)
         << "Brand" << setw(6) << "Qty" << setw(6) << "Unit" << setw(8)
         << "Price" << setw(10) << "Discount" << setw(15) << "FinalPrice" << "\n";
    cout << "----------------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        if (shopID != -1 && itemShopID[i] != shopID)
            continue;

        float discountAmount = (itemTotal[i] * productDiscount[i]) / 100.0;
        long finalProductPricep = itemTotal[i] - discountAmount ;

        cout << left << setw(6) << shownItems + 1
             << setw(13) << itemName[i]
             << setw(13) << brandName[i]
             << setw(6) << itemQty[i]
             << setw(6) << itemUnit[i]
             << setw(8) << unitPrice[i]
             << setw(10) << discountAmount
             << setw(15) << finalProductPricep<< "\n";

        baseTotal += itemTotal[i];
        totalDiscount += discountAmount;
        totalCGST += (itemTotal[i] * productCGST[i]);
        totalSGST += (itemTotal[i] * productSGST[i]);
        shownItems++;
    }

    if (shownItems == 0) {
        cout << "No items purchased in this shop.\n";
        return;
    }

    if (shopID == 2) {
        for (int i = 0; i < count; i++) {
            if (itemShopID[i] == 2 && itemQty[i] == 12) {
                float extra = (baseTotal * 0.10);
                totalDiscount += extra;
                cout << "----------------------------------------------------------------------\n";
                cout << "----------------------------------------------------------------------\n";
                cout << "Extra 10% discount applied for 12 quantity in utensils.\n";
                break;
            }
        }
    }

    float finalAmount = baseTotal + totalCGST + totalSGST - totalDiscount;

    cout << "----------------------------------------------------------------------\n";
    cout << "Items: " << shownItems << "\n";
    cout << "Total (before tax/discount): Rs." << baseTotal << "\n";
    cout << "CGST Total: Rs." << totalCGST << "\n";
    cout << "SGST Total: Rs." << totalSGST << "\n";
    cout << "Total Discount: Rs." << totalDiscount << "\n";
    cout << "Final Amount: Rs." << finalAmount << "\n";
    cout << "=============================================\n";
}

void deleteItem(int index) {
    if (index < 0 || index >= count) {
        cout << "Invalid item number!\n";
        return;
    }

    for (int i = index; i < count - 1; i++) {
        strcpy(itemName[i], itemName[i + 1]);
        strcpy(brandName[i], brandName[i + 1]);
        strcpy(itemUnit[i], itemUnit[i + 1]);
        itemQty[i] = itemQty[i + 1];
        unitPrice[i] = unitPrice[i + 1];
        itemTotal[i] = itemTotal[i + 1];
        productCGST[i] = productCGST[i + 1];
        productSGST[i] = productSGST[i + 1];
        productDiscount[i] = productDiscount[i + 1];
        itemShopID[i] = itemShopID[i + 1];
    }

    count--;
    cout << "Item deleted successfully!\n";
}


void shopMenu(const char* shopName, const char* items[], int prices[], const char* brands[][4], const char* units[], float cgst, float sgst, int shopID) {
    int subMenuChoice;
    do {
        cout << "\n====== " << shopName << " ======\n";

        for (int i = 0; i < 5; i++) {
            cout << (i + 1) << ". " << items[i] << " - Rs." << prices[i] << "\n";
        }

        if (shopID == 2) { // Utensil shop
            cout << "6. Crockery Menu 🍽️\n";
            cout << "7. Show Bill 🧾\n";
        } else {
            cout << "6. Show Bill 🧾\n";
        }

        cout << "Enter your choice: ";
        int itemChoice;
        cin >> itemChoice;

        // Crockery Handling
        if (shopID == 2 && itemChoice == 6) {
            handleCrockery(cgst, sgst, shopID); // function must exist
        }
        // Show Bill
        else if ((shopID != 2 && itemChoice == 6) || (shopID == 2 && itemChoice == 7)) {
            showBill(shopID);
        }
        // Select item 1-5
        else if (itemChoice >= 1 && itemChoice <= 5) {
            const char* itemSelected = items[itemChoice - 1];
            int price = prices[itemChoice - 1];
            const char* unit = units[itemChoice - 1];

            cout << "\nAvailable Brands:\n";
            for (int i = 0; i < 4; i++) {
                float brandDiscount = (shopID == 0) ? clothDiscounts[i] : 5;
                cout << i + 1 << ". " << brands[itemChoice - 1][i] << " (Discount: " << brandDiscount << "%)\n";
            }

            int brandChoice;
            cout << "Select Brand (1-4): ";
            cin >> brandChoice;

            if (brandChoice < 1 || brandChoice > 4) {
                cout << "Invalid brand selection!\n";
                continue;
            }

            const char* selectedBrand = brands[itemChoice - 1][brandChoice - 1];
            int qty;
            cout << "Enter quantity (1-10): ";
            cin >> qty;
            if (qty < 1 || qty > 10) qty = 1;

            float discount = (shopID == 0) ? clothDiscounts[brandChoice - 1] : 5;
            addItem(itemSelected, selectedBrand, qty, price, cgst, sgst, discount, shopID, unit);
        }
        else {
            cout << "Invalid option!\n";
        }

        // Ask to return to main or stay in submenu
        cout << "\n1. Main Menu\n2. Sub Menu\nEnter your choice: ";
        cin >> subMenuChoice;

    } while (subMenuChoice == 2);  // loop only if Sub Menu selected
}


int main() {
    int choice;
    do {
        cout << "\n-------- SELECT SHOP --------\n";
       cout << "1. Cloth Shop\n2. Electronics Shop\n3. Utensils Shop\n4. Grocery Shop\n5. Show Final Bill\n6. Paid and Exit\n7. Delete Item\n8.Exit the Shop\nEnter your choice: ";

        cin >> choice;

        switch (choice) 
        {
            case 1:
                shopMenu("CLOTH SHOP", clothItems, clothPrices, clothBrands, clothUnits, 0.06, 0.06, 0);
                 break;

            case 2:
                shopMenu("ELECTRONICS SHOP", electronicItems, electronicPrices, electronicBrands, electronicUnits, 0.12, 0.12, 1);
                break;
            case 3:
                shopMenu("UTENSILS SHOP", utensilItems, utensilPrices, utensilBrands, utensilUnits, 0.05, 0.05, 2);
                break;
            case 4:
                shopMenu("GROCERY SHOP", groceryItems, groceryPrices, groceryBrands, groceryUnits, 0.02, 0.02, 3);
                break;
            case 5:
                showBill();
                break;

            case 6:
            {
                showBill();
                float totalAmount = 0;
                for (int i = 0; i < count; i++) {
                    float discountAmount = (itemTotal[i] * productDiscount[i]) / 100.0;
                    float finalProductPrice = itemTotal[i] - discountAmount + (itemTotal[i] * (productCGST[i] + productSGST[i]));
                    totalAmount += finalProductPrice;
                }
                payment(totalAmount);
                cout << "\nPayment completed. Thank you for shopping!\n";
                break;
            }

            case 7:
                if (count == 0) {
                         cout << "No items to delete.\n";
                         break;  // goes back to main menu
                    }
                    showBill(); // show current bill before deleting
                    int delIndex;
                    cout << "Enter item number to delete: ";
                        cin >> delIndex;
                    deleteItem(delIndex - 1);  // adjust to 0-based index
                    break;  // this returns control to the main menu loop
            case 8:
                {
                cout << "Thank-you .\n";
                return 0; // Exit the program
                }

             default :
            {
                cout << "Invalid choice!\n";
            }
       }
    } while (choice != 6);

    return 0;
}
