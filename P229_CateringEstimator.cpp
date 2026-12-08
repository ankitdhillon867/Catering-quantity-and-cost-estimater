// ============================================================
// P229 : Catering Quantity & Cost Estimator
// Course : Object Oriented Programming Lab (C++)
// Concepts: Classes & Objects, Function Overloading, Structures,
//           Array of Objects, Constant Members, I/O Formatting
// ============================================================
#include <iostream>
#include <iomanip>
#include <cstring>
#include <string>
using namespace std;

// ---------- Exception class ----------
class CateringException {
    char msg[80];
public:
    CateringException(const char* m) { strncpy(msg, m, 79); msg[79] = '\0'; }
    const char* what() const { return msg; }
};

// ---------- Structures ----------
struct Ingredient {            // data for ONE standard serving
    char   name[25];
    char   unit[8];
    double qtyPerServing;
    double costPerUnit;
};

struct ShoppingItem {          // one line of the shopping list
    char   name[25];
    char   unit[8];
    double qty;
    double cost;
};

// ---------- Recipe class ----------
class Recipe {
    char       name[30];
    Ingredient items[10];
    int        count;
public:
    Recipe() : count(0) { name[0] = '\0'; }

    void setName(const char* n) { strncpy(name, n, 29); name[29] = '\0'; }

    void addIngredient(const char* n, const char* u, double q, double c) {
        if (count >= 10) throw CateringException("Recipe is full (max 10 ingredients)");
        strncpy(items[count].name, n, 24); items[count].name[24] = '\0';
        strncpy(items[count].unit, u, 7);  items[count].unit[7]  = '\0';
        items[count].qtyPerServing = q;
        items[count].costPerUnit   = c;
        count++;
    }

    const char* getName() const { return name; }
    int getCount() const { return count; }
    const Ingredient& getItem(int i) const { return items[i]; }
};

// ---------- Catering planner ----------
class CateringPlanner {
    const double servingSize;      // constant: standard servings per guest
    Recipe       recipes[3];       // 1 = Veg, 2 = Non-Veg, 3 = Snack Box
    ShoppingItem list[10];
    int          listCount;
    double       totalCost;
    int          lastGuests;
    int          lastMenu;
    double       lastWastage;

public:
    CateringPlanner()
        : servingSize(1.0), listCount(0), totalCost(0),
          lastGuests(0), lastMenu(0), lastWastage(0) {

        recipes[0].setName("Veg Meal");
        recipes[0].addIngredient("Rice",        "kg", 0.12, 60);
        recipes[0].addIngredient("Dal",         "kg", 0.05, 120);
        recipes[0].addIngredient("Paneer",      "kg", 0.06, 320);
        recipes[0].addIngredient("Vegetables",  "kg", 0.10, 50);
        recipes[0].addIngredient("Atta",        "kg", 0.08, 40);
        recipes[0].addIngredient("Oil",         "L",  0.01, 150);

        recipes[1].setName("Non-Veg Meal");
        recipes[1].addIngredient("Rice",        "kg", 0.12, 60);
        recipes[1].addIngredient("Chicken",     "kg", 0.15, 240);
        recipes[1].addIngredient("Atta",        "kg", 0.08, 40);
        recipes[1].addIngredient("Spices",      "kg", 0.01, 400);
        recipes[1].addIngredient("Oil",         "L",  0.015, 150);

        recipes[2].setName("Snack Box");
        recipes[2].addIngredient("Potato",      "kg", 0.10, 30);
        recipes[2].addIngredient("Gram Flour",  "kg", 0.05, 90);
        recipes[2].addIngredient("Bread",       "pcs", 2.0, 4);
        recipes[2].addIngredient("Oil",         "L",  0.03, 150);
    }

    double getServingSize() const { return servingSize; }

    // ---- Overload 1: guest count only (default menu = Veg, no wastage) ----
    void estimate(int guests) {
        estimate(guests, 1);
    }

    // ---- Overload 2: guest count and menu type (no wastage) ----
    void estimate(int guests, int menu) {
        estimate(guests, menu, 0.0);
    }

    // ---- Overload 3: guest count, menu type and wastage percentage ----
    void estimate(int guests, int menu, double wastage) {
        if (guests <= 0 || guests > 10000)
            throw CateringException("Invalid guest count (allowed 1 to 10000)");
        if (menu < 1 || menu > 3)
            throw CateringException("Invalid menu type (use 1, 2 or 3)");
        if (wastage < 0 || wastage > 50)
            throw CateringException("Invalid wastage (allowed 0 to 50 percent)");

        const Recipe& r = recipes[menu - 1];
        listCount = 0;
        totalCost = 0;

        for (int i = 0; i < r.getCount(); i++) {
            const Ingredient& ing = r.getItem(i);
            double qty = ing.qtyPerServing * guests * servingSize * (1.0 + wastage / 100.0);
            strcpy(list[listCount].name, ing.name);
            strcpy(list[listCount].unit, ing.unit);
            list[listCount].qty  = qty;
            list[listCount].cost = qty * ing.costPerUnit;
            totalCost += list[listCount].cost;
            listCount++;
        }
        lastGuests  = guests;
        lastMenu    = menu;
        lastWastage = wastage;
    }

    double costPerGuest() const {
        return (lastGuests > 0) ? totalCost / lastGuests : 0.0;
    }

    void printShoppingList() const {
        if (listCount == 0) { cout << "Nothing estimated yet.\n"; return; }
        cout << "\n================= CATERING SHOPPING LIST =================\n";
        cout << "Menu    : " << recipes[lastMenu - 1].getName() << "\n";
        cout << "Guests  : " << lastGuests << "\n";
        cout << "Wastage : " << fixed << setprecision(1) << lastWastage << " %\n";
        cout << string(58, '-') << "\n";
        cout << left  << setw(5)  << "No."
             << setw(16) << "Item"
             << right << setw(10) << "Quantity"
             << setw(7)  << "Unit"
             << setw(14) << "Cost (Rs)" << "\n";
        cout << string(58, '-') << "\n";
        for (int i = 0; i < listCount; i++) {
            cout << left  << setw(5)  << (i + 1)
                 << setw(16) << list[i].name
                 << right << fixed << setprecision(2) << setw(10) << list[i].qty
                 << setw(7)  << list[i].unit
                 << setw(14) << list[i].cost << "\n";
        }
        cout << string(58, '-') << "\n";
        cout << left  << setw(38) << "TOTAL COST (Rs)"
             << right << setw(20) << totalCost << "\n";
        cout << left  << setw(38) << "COST PER GUEST (Rs)"
             << right << setw(20) << costPerGuest() << "\n\n";
    }
};

// ---------- main ----------
int main() {
    CateringPlanner planner;
    int choice, guests, menu;
    double wastage;

    do {
        cout << "\n--- CATERING QUANTITY & COST ESTIMATOR ---\n"
             << "Menu types: 1 = Veg Meal, 2 = Non-Veg Meal, 3 = Snack Box\n"
             << "1. Estimate by guest count only (Veg Meal, no wastage)\n"
             << "2. Estimate by guest count and menu type\n"
             << "3. Estimate by guest count, menu type and wastage %\n"
             << "4. Demo: shopping list for 100 guests\n"
             << "0. Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) break;

        try {
            switch (choice) {
                case 1:
                    cout << "Guests: "; cin >> guests;
                    planner.estimate(guests);
                    planner.printShoppingList();
                    break;
                case 2:
                    cout << "Guests: "; cin >> guests;
                    cout << "Menu type (1-3): "; cin >> menu;
                    planner.estimate(guests, menu);
                    planner.printShoppingList();
                    break;
                case 3:
                    cout << "Guests: "; cin >> guests;
                    cout << "Menu type (1-3): "; cin >> menu;
                    cout << "Wastage % (0-50): "; cin >> wastage;
                    planner.estimate(guests, menu, wastage);
                    planner.printShoppingList();
                    break;
                case 4:
                    cout << "\n>> estimate(100)           [guests only]";
                    planner.estimate(100);
                    planner.printShoppingList();
                    cout << ">> estimate(100, 2)        [guests + menu]";
                    planner.estimate(100, 2);
                    planner.printShoppingList();
                    cout << ">> estimate(100, 1, 10.0)  [guests + menu + wastage]";
                    planner.estimate(100, 1, 10.0);
                    planner.printShoppingList();
                    break;
                case 0:
                    cout << "Goodbye!\n";
                    break;
                default:
                    cout << "Invalid choice.\n";
            }
        } catch (CateringException& e) {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);

    return 0;
}
