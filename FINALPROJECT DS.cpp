#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <chrono>
using namespace std;

// ===== SHARED: Product, catalogue, printing, input =====

class Product {
public:
    int id;
    string name;
    string category;
    double price;
    double rating;
    bool limited;

    Product(int i, string n, string c, double p, double r, bool l) {
        id = i;
        name = n;
        category = c;
        price = p;
        rating = r;
        limited = l;
    }
};

vector<Product> buildCatalogue() {
    vector<Product> c;
    c.push_back(Product(1,  "Midnight Spirit Hoodie",       "Apparel",   5200, 4.8, false));
    c.push_back(Product(2,  "Kitsune Shrine Coat",          "Apparel",   9000, 4.9, true));
    c.push_back(Product(3,  "Neon Ronin Bomber Jacket",     "Apparel",   8300, 4.7, false));
    c.push_back(Product(4,  "Moonlit Garden Knit Sweater",  "Apparel",   3900, 4.5, false));
    c.push_back(Product(5,  "Samurai Dusk Cargo Pants",     "Apparel",   3400, 4.4, false));
    c.push_back(Product(6,  "Dragon Tide Collector Figure", "Figurine",  4500, 4.9, false));
    c.push_back(Product(7,  "Sakura Guardian Mini Figure",  "Figurine",  1800, 4.6, false));
    c.push_back(Product(8,  "Cyber Oni Statue",             "Figurine",  5000, 4.8, true));
    c.push_back(Product(9,  "Lantern Festival Figure",      "Figurine",  2800, 4.5, false));
    c.push_back(Product(10, "Tempest Ronin Display Figure", "Figurine",  3800, 4.7, false));
    c.push_back(Product(11, "Starfall City Art Poster",     "Poster",     700, 4.3, false));
    c.push_back(Product(12, "Spirit Forest Framed Print",   "Poster",    2000, 4.6, false));
    c.push_back(Product(13, "Crimson Torii Gate Poster",    "Poster",     850, 4.4, false));
    c.push_back(Product(14, "Midnight Rail Journey Print",  "Poster",    1400, 4.5, false));
    c.push_back(Product(15, "Eclipse Dragon Signed Print",  "Poster",    3000, 4.9, true));
    c.push_back(Product(16, "Ink Wave Tote Bag",            "Accessory", 1000, 4.2, false));
    c.push_back(Product(17, "Enamel Pin Set",               "Accessory",  500, 4.5, true));
    c.push_back(Product(18, "Paper Crane Keychain",         "Accessory",  600, 4.3, false));
    c.push_back(Product(19, "Lunar Fox Pendant Necklace",   "Accessory", 1350, 4.6, false));
    c.push_back(Product(20, "Koi Pond Silk Scarf",          "Accessory", 2100, 4.7, false));
    return c;
}

// Always stays in id order (we only ever sort copies), so binary search by id works on it.
vector<Product> catalogue;

void printHeader() {
    cout << left;
    cout << setw(4) << "ID"
         << setw(30) << "Name"
         << setw(11) << "Category"
         << setw(12) << "Price (PKR)"
         << setw(8) << "Rating"
         << "Limited" << endl;
    cout << "---------------------------------------------------------------------------" << endl;
}

void printOneProduct(Product p) {
    cout << left;
    cout << setw(4) << p.id
         << setw(30) << p.name
         << setw(11) << p.category;
    cout << "Rs " << setw(9) << (long long)p.price;
    cout << setw(8) << p.rating;
    if (p.limited) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    cout << endl;
}

void printProducts(vector<Product>& list) {
    printHeader();
    int n = list.size();
    for (int i = 0; i < n; i++) {
        printOneProduct(list[i]);
    }
}

void printRs(long long amount) {
    cout << "Rs " << amount;
}

int readInt() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "That is not a number. Try again: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

string readLine() {
    string s;
    getline(cin, s);
    return s;
}

// ===== Cart, Undo =====

class CartItem {
public:
    int productId;
    string name;
    double price;
    int quantity;

    CartItem(int i, string n, double p, int q) {
        productId = i;
        name = n;
        price = p;
        quantity = q;
    }
};

class UndoAction {
public:
    int productId;
    int quantity;

    UndoAction() {
        productId = 0;
        quantity = 0;
    }

    UndoAction(int id, int q) {
        productId = id;
        quantity = q;
    }
};

// Stack = last in, first out. top is the index of the newest item (-1 means empty).
class Stack {
public:
    UndoAction data[100];
    int top;

    Stack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == 99;
    }

    bool push(UndoAction a) {
        if (isFull()) {
            return false;
        }
        top++;
        data[top] = a;
        return true;
    }

    UndoAction pop() {
        UndoAction a = data[top];
        top--;
        return a;
    }

    void clear() {
        top = -1;
    }
};

vector<CartItem> cart;
Stack undoStack;

bool addToCart(Product p, int qty) {
    if (undoStack.isFull()) {
        cout << "Undo history is full." << endl;
        return false;
    }
    bool found = false;
    int n = cart.size();
    for (int i = 0; i < n; i++) {
        if (cart[i].productId == p.id) {
            cart[i].quantity = cart[i].quantity + qty;
            found = true;
        }
    }
    if (found == false) {
        cart.push_back(CartItem(p.id, p.name, p.price, qty));
    }
    undoStack.push(UndoAction(p.id, qty));
    return true;
}

bool undoLastAdd() {
    if (undoStack.isEmpty()) {
        return false;
    }
    UndoAction last = undoStack.pop();
    int n = cart.size();
    for (int i = 0; i < n; i++) {
        if (cart[i].productId == last.productId) {
            cart[i].quantity = cart[i].quantity - last.quantity;
            if (cart[i].quantity <= 0) {
                cart.erase(cart.begin() + i);
            }
            break;
        }
    }
    return true;
}

double cartTotal() {
    double total = 0;
    int n = cart.size();
    for (int i = 0; i < n; i++) {
        total = total + cart[i].price * cart[i].quantity;
    }
    return total;
}

void showCart() {
    if (cart.empty()) {
        cout << "The cart is empty." << endl;
        return;
    }
    int n = cart.size();
    for (int i = 0; i < n; i++) {
        cout << cart[i].name << " x" << cart[i].quantity
             << "  (Rs " << (long long)(cart[i].price * cart[i].quantity) << ")" << endl;
    }
    cout << "Total: Rs " << (long long)cartTotal() << endl;
}

// ===== Sorting, Search, Benchmark =====

void swapProducts(Product& a, Product& b) {
    Product temp = a;
    a = b;
    b = temp;
}

long long comparisonCount = 0;

// sortBy: 1 = price (cheap first), 2 = rating (best first), 3 = name (A to Z), anything else = id.
// Returns true when a is in the WRONG place compared to b (a should come after b).
// Every comparison in both sorts goes through here, so this is where we count them.
bool outOfOrder(Product a, Product b, int sortBy) {
    comparisonCount++;
    if (sortBy == 1) return a.price > b.price;
    if (sortBy == 2) return a.rating < b.rating;
    if (sortBy == 3) return a.name > b.name;
    return a.id > b.id;
}

// Like sorting cards in your hand: take the next card (current) and slide the bigger
// cards one step right until there is a gap where current belongs.
void insertionSortProducts(vector<Product>& list, int sortBy) {
    int n = list.size();
    for (int i = 1; i < n; i++) {
        Product current = list[i];
        int j = i - 1;
        while (j >= 0 && outOfOrder(list[j], current, sortBy)) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = current;
    }
}

// Swap neighbours that are in the wrong order. After each pass the last unsorted item is
// in its final place, so the inner loop can stop one step earlier (n - 1 - pass).
// If a whole pass makes no swap, the list is already sorted and we stop early.
void bubbleSortProducts(vector<Product>& list, int sortBy) {
    int n = list.size();
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            if (outOfOrder(list[j], list[j + 1], sortBy)) {
                swapProducts(list[j], list[j + 1]);
                swapped = true;
            }
        }
        if (swapped == false) {
            break;
        }
    }
}

// The list must already be sorted by what we search for. Each step looks at the middle
// and throws away the half that cannot contain the target. Returns the index, or -1.
// The & means the list is not copied; without it every search would copy the whole list.
int binarySearchById(vector<Product>& list, int targetId) {
    int low = 0;
    int high = list.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (list[mid].id == targetId) {
            return mid;
        } else if (list[mid].id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// The list must be sorted A to Z by name first.
int binarySearchByName(vector<Product>& list, string targetName) {
    int low = 0;
    int high = list.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (list[mid].name == targetName) {
            return mid;
        } else if (list[mid].name < targetName) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// Benchmark part 1: count comparisons. The count is the same on every run and every computer.
long long countComparisons(vector<Product> list, bool useInsertion) {
    comparisonCount = 0;
    if (useInsertion) {
        insertionSortProducts(list, 1);
    } else {
        bubbleSortProducts(list, 1);
    }
    return comparisonCount;
}

void printBenchmarkRow(string label, vector<Product>& list) {
    long long insertionCount = countComparisons(list, true);
    long long bubbleCount = countComparisons(list, false);
    cout << left << setw(32) << label
         << setw(12) << insertionCount
         << bubbleCount << endl;
}

// Benchmark part 2: a stopwatch. Each sort gets its own copy of the same scrambled list.
// Always the same 3 steps: start the clock, run the sort, stop the clock.
void runTimingTest(int n) {
    int baseCount = catalogue.size();
    vector<Product> big;
    for (int i = 0; i < n; i++) {
        Product p = catalogue[i % baseCount];
        p.price = (i * 7919) % 10007;
        big.push_back(p);
    }
    vector<Product> copyForInsertion = big;
    vector<Product> copyForBubble = big;

    auto start1 = chrono::steady_clock::now();
    insertionSortProducts(copyForInsertion, 1);
    auto stop1 = chrono::steady_clock::now();
    long long insertionMs = chrono::duration_cast<chrono::milliseconds>(stop1 - start1).count();

    auto start2 = chrono::steady_clock::now();
    bubbleSortProducts(copyForBubble, 1);
    auto stop2 = chrono::steady_clock::now();
    long long bubbleMs = chrono::duration_cast<chrono::milliseconds>(stop2 - start2).count();

    cout << "\nPart 2: stopwatch on " << n << " products" << endl;
    cout << "  Insertion sort: " << insertionMs << " ms" << endl;
    cout << "  Bubble sort:    " << bubbleMs << " ms" << endl;
}

void runBenchmark() {
    vector<Product> asIs = catalogue;

    vector<Product> alreadySorted = catalogue;
    insertionSortProducts(alreadySorted, 1);

    vector<Product> reversed = alreadySorted;
    int n = reversed.size();
    for (int i = 0; i < n / 2; i++) {
        swapProducts(reversed[i], reversed[n - 1 - i]);
    }

    cout << "\nComparisons needed to sort " << n << " products by price" << endl;
    cout << left << setw(32) << "Case" << setw(12) << "Insertion" << "Bubble" << endl;
    cout << "-------------------------------------------------" << endl;
    printBenchmarkRow("Catalogue as it is (id order)", asIs);
    printBenchmarkRow("Already sorted (best case)", alreadySorted);
    printBenchmarkRow("Reversed (worst case)", reversed);

    runTimingTest(3000);
}

// ===== Heap, Limited Drops =====

class Preorder {
public:
    string customerName;
    int productId;
    bool isVip;
    int arrival;

    Preorder(string n, int id, bool vip, int a) {
        customerName = n;
        productId = id;
        isVip = vip;
        arrival = a;
    }
};

vector<Preorder> preorderList;   // the details, stored at index (arrival - 1)
vector<int> preorderHeap;        // the min-heap: it holds only priority numbers
int nextArrival = 1;
int limitedStockLeft = 5;

void swapInts(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

// Every customer gets ONE priority number and the SMALLEST number is served first.
// VIP: priority = arrival number (1, 2, 3...). Regular: arrival number + 1000.
// So every VIP beats every regular customer, and inside a group the earlier arrival
// wins. That is the fairness rule: loyalty first, then first come first served.
int makePriority(bool isVip, int arrival) {
    if (isVip) {
        return arrival;
    }
    return arrival + 1000;
}

int arrivalFromPriority(int priority) {
    if (priority >= 1000) {
        return priority - 1000;
    }
    return priority;
}

// The heap is a tree stored in a vector. For the item at index i:
// parent = (i - 1) / 2, left child = 2 * i + 1, right child = 2 * i + 2.
// Insert: add at the end, then swap upward while the new number is smaller than its parent.
void insertMin(vector<int>& heap, int value) {
    heap.push_back(value);
    int i = heap.size() - 1;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent] <= heap[i]) {
            break;
        }
        swapInts(heap[parent], heap[i]);
        i = parent;
    }
}

// Push the number at index i downward, swapping with the smaller child, until the
// heap rule is true again. A while loop is used instead of recursion.
void heapifyDown(vector<int>& heap, int i) {
    int n = heap.size();
    bool moving = true;
    while (moving) {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && heap[left] < heap[smallest]) {
            smallest = left;
        }
        if (right < n && heap[right] < heap[smallest]) {
            smallest = right;
        }
        if (smallest != i) {
            swapInts(heap[i], heap[smallest]);
            i = smallest;
        } else {
            moving = false;
        }
    }
}

// Remove the top (smallest) number: move the last number to the top, then heapify down.
// The caller must check the heap is not empty first.
int deleteRoot(vector<int>& heap) {
    int root = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (heap.empty() == false) {
        heapifyDown(heap, 0);
    }
    return root;
}

// ===== Graph, Dijkstra, Delivery =====

const int INF = 999999;
const int NUM_CITIES = 6;
const int MAX_ROADS = 4;

const int RIDER_RS_PER_KM = 2;
const int STORE_BASE_RS = 150;
const int STORE_KM_PER_RS = 10;

string cityNames[NUM_CITIES] = {"Karachi", "Lahore", "Islamabad", "Peshawar", "Quetta", "Multan"};

// Adjacency list in arrays: row c belongs to city c.
// roadCount[c] = how many roads city c has, roadTo[c][k] = where its road k leads,
// roadKm[c][k] = how long that road is. Example: Peshawar (3) has one road,
// so roadCount[3] = 1, roadTo[3][0] = 2 (Islamabad), roadKm[3][0] = 170.
int roadCount[NUM_CITIES];
int roadTo[NUM_CITIES][MAX_ROADS];
int roadKm[NUM_CITIES][MAX_ROADS];

// A road works both ways, so it is written into the list of both cities.
void addRoad(int a, int b, int km) {
    roadTo[a][roadCount[a]] = b;
    roadKm[a][roadCount[a]] = km;
    roadCount[a]++;

    roadTo[b][roadCount[b]] = a;
    roadKm[b][roadCount[b]] = km;
    roadCount[b]++;
}

void buildGraph() {
    addRoad(0, 5, 890);
    addRoad(0, 4, 690);
    addRoad(4, 5, 750);
    addRoad(5, 1, 340);
    addRoad(5, 2, 550);
    addRoad(1, 2, 380);
    addRoad(2, 3, 170);
}

// Dijkstra: shortest[c] = best distance found so far from start to city c,
// cameFrom[c] = the city we were in just before c (used to print the route).
// 1) The start city is 0 km away and every other city is "infinity" for now.
// 2) Pick the closest city that is not finished yet.
// 3) For each road leaving it, check if going through this city is shorter. If yes, remember it.
// 4) Mark the city finished and repeat.
void dijkstra(int start, int shortest[], int cameFrom[]) {
    bool done[NUM_CITIES];
    for (int i = 0; i < NUM_CITIES; i++) {
        shortest[i] = INF;
        cameFrom[i] = -1;
        done[i] = false;
    }
    shortest[start] = 0;

    for (int round = 0; round < NUM_CITIES; round++) {
        int current = -1;
        int smallest = INF;
        for (int city = 0; city < NUM_CITIES; city++) {
            if (done[city] == false && shortest[city] < smallest) {
                smallest = shortest[city];
                current = city;
            }
        }
        if (current == -1) {
            break;
        }
        done[current] = true;

        for (int k = 0; k < roadCount[current]; k++) {
            int neighbour = roadTo[current][k];
            int newDistance = shortest[current] + roadKm[current][k];
            if (newDistance < shortest[neighbour]) {
                shortest[neighbour] = newDistance;
                cameFrom[neighbour] = current;
            }
        }
    }
}

void showCharges(int km) {
    int riderCharge = km * RIDER_RS_PER_KM;
    int storeFee = STORE_BASE_RS + km / STORE_KM_PER_RS;
    cout << "Rider charge: ";
    printRs(riderCharge);
    cout << endl;
    cout << "OtakuMart fee: ";
    printRs(storeFee);
    cout << endl;
    cout << "Total delivery cost: ";
    printRs(riderCharge + storeFee);
    cout << endl;
}

void showRoute(int from, int to) {
    int shortest[NUM_CITIES];
    int cameFrom[NUM_CITIES];
    dijkstra(from, shortest, cameFrom);

    if (shortest[to] == INF) {
        cout << "No route exists between these cities." << endl;
        return;
    }

    // Walk backwards from the destination to the start using cameFrom,
    // then print the path from the end to the beginning so it reads start -> destination.
    int path[NUM_CITIES];
    int length = 0;
    int city = to;
    while (city != -1) {
        path[length] = city;
        length++;
        city = cameFrom[city];
    }

    cout << "Shortest route: ";
    for (int i = length - 1; i >= 0; i--) {
        cout << cityNames[path[i]];
        if (i > 0) {
            cout << " -> ";
        }
    }
    cout << endl;
    cout << "Total distance: " << shortest[to] << " km" << endl;
    showCharges(shortest[to]);
}

// ===== MENUS AND MAIN (each person owns the menu of their own module) =====

// ----- products, search, benchmark -----

vector<Product> filterByCategory(vector<Product>& list, string category) {
    vector<Product> result;
    int n = list.size();
    for (int i = 0; i < n; i++) {
        if (list[i].category == category) {
            result.push_back(list[i]);
        }
    }
    return result;
}

void viewProductsMenu() {
    int choice = -1;
    while (choice < 0 || choice > 5) {
        cout << "\n1 Apparel" << endl;
        cout << "2 Figurine" << endl;
        cout << "3 Poster" << endl;
        cout << "4 Accessory" << endl;
        cout << "5 All Categories" << endl;
        cout << "0 Back" << endl;
        cout << "Choose category: ";
        choice = readInt();
        if (choice < 0 || choice > 5) {
            cout << "Please enter a number from 0 to 5." << endl;
        }
    }

    if (choice == 0) {
        return;
    }

    int sortChoice = 0;
    while (sortChoice != 1 && sortChoice != 2) {
        cout << "\n1 Cheapest First" << endl;
        cout << "2 Best Rated First" << endl;
        cout << "Choose sorting method: ";
        sortChoice = readInt();
        if (sortChoice != 1 && sortChoice != 2) {
            cout << "Please enter 1 or 2." << endl;
        }
    }

    vector<Product> view;
    if (choice == 5) {
        view = catalogue;
    } else {
        string category;
        if (choice == 1) {
            category = "Apparel";
        } else if (choice == 2) {
            category = "Figurine";
        } else if (choice == 3) {
            category = "Poster";
        } else {
            category = "Accessory";
        }
        view = filterByCategory(catalogue, category);
    }

    if (sortChoice == 1) {
        insertionSortProducts(view, 1);
    } else {
        bubbleSortProducts(view, 2);
    }
    printProducts(view);
}

void searchMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n1 Search by ID" << endl;
        cout << "2 Search by Name" << endl;
        cout << "0 Back" << endl;
        cout << "Choose: ";
        choice = readInt();

        if (choice == 1) {
            cout << "Enter product ID: ";
            int id = readInt();
            int pos = binarySearchById(catalogue, id);
            if (pos == -1) {
                cout << "Product not found." << endl;
            } else {
                printHeader();
                printOneProduct(catalogue[pos]);
            }
        } else if (choice == 2) {
            cout << "Enter product name: ";
            string name = readLine();
            vector<Product> sortedList = catalogue;
            insertionSortProducts(sortedList, 3);
            int pos = binarySearchByName(sortedList, name);
            if (pos == -1) {
                cout << "Product not found." << endl;
            } else {
                printHeader();
                printOneProduct(sortedList[pos]);
            }
        } else if (choice != 0) {
            cout << "Please enter a number from 0 to 2." << endl;
        }
    }
}

// ----- cart -----

void cartMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n1 Add Item" << endl;
        cout << "2 Undo Last Add" << endl;
        cout << "3 View Cart" << endl;
        cout << "0 Back" << endl;
        cout << "Choose: ";
        choice = readInt();

        if (choice == 1) {
            cout << "Enter product ID: ";
            int id = readInt();
            int pos = binarySearchById(catalogue, id);

            if (pos == -1) {
                cout << "Product not found." << endl;
            } else if (catalogue[pos].limited) {
                cout << "Use the preorder menu for limited products." << endl;
            } else {
                int qty = 0;
                while (qty < 1 || qty > 10) {
                    cout << "Enter quantity (1-10): ";
                    qty = readInt();
                    if (qty < 1 || qty > 10) {
                        cout << "Please enter a number from 1 to 10." << endl;
                    }
                }
                if (addToCart(catalogue[pos], qty)) {
                    cout << qty << " x " << catalogue[pos].name << " added to cart." << endl;
                }
            }
        } else if (choice == 2) {
            if (undoLastAdd()) {
                cout << "Last addition undone." << endl;
            } else {
                cout << "Nothing to undo." << endl;
            }
        } else if (choice == 3) {
            showCart();
        } else if (choice != 0) {
            cout << "Please enter a number from 0 to 3." << endl;
        }
    }
}

// ----- limited drop preorders -----

void preorderMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << "\nPieces left: " << limitedStockLeft << endl;
        cout << "1 Add Preorder" << endl;
        cout << "2 Release Next Preorder" << endl;
        cout << "3 View Waiting Preorders" << endl;
        cout << "0 Back" << endl;
        cout << "Choose: ";
        choice = readInt();

        if (choice == 1) {
            printHeader();
            int n = catalogue.size();
            for (int i = 0; i < n; i++) {
                if (catalogue[i].limited) {
                    printOneProduct(catalogue[i]);
                }
            }

            cout << "Enter product ID: ";
            int id = readInt();
            int pos = binarySearchById(catalogue, id);

            if (pos == -1 || catalogue[pos].limited == false) {
                cout << "This is not a limited product." << endl;
            } else if (nextArrival > 999) {
                cout << "Preorder list is full." << endl;
            } else {
                cout << "Enter customer name: ";
                string name = readLine();
                int vipChoice = 0;
                while (name != "" && vipChoice != 1 && vipChoice != 2) {
                    cout << "VIP? (1 = Yes, 2 = No): ";
                    vipChoice = readInt();
                    if (vipChoice != 1 && vipChoice != 2) {
                        cout << "Please enter 1 or 2." << endl;
                    }
                }

                if (name == "") {
                    cout << "Name cannot be empty." << endl;
                } else {
                    Preorder p(name, id, vipChoice == 1, nextArrival);
                    preorderList.push_back(p);
                    insertMin(preorderHeap, makePriority(p.isVip, p.arrival));
                    cout << "Preorder added. Number: " << nextArrival << endl;
                    nextArrival++;
                }
            }
        } else if (choice == 2) {
            if (preorderHeap.empty()) {
                cout << "No preorders waiting." << endl;
            } else {
                int priority = deleteRoot(preorderHeap);
                int arrival = arrivalFromPriority(priority);
                Preorder p = preorderList[arrival - 1];
                int pos = binarySearchById(catalogue, p.productId);

                if (limitedStockLeft > 0) {
                    limitedStockLeft--;
                    if (p.isVip) {
                        cout << "VIP ";
                    } else {
                        cout << "Regular ";
                    }
                    cout << p.customerName << " gets " << catalogue[pos].name << endl;
                } else {
                    cout << "Sorry, the drop is sold out for " << p.customerName << "." << endl;
                }
                preorderList[arrival - 1].customerName = "";
            }
        } else if (choice == 3) {
            cout << "Preorders waiting: " << preorderHeap.size() << endl;
        } else if (choice != 0) {
            cout << "Please enter a number from 0 to 3." << endl;
        }
    }
}

// ----- delivery planner -----

void routeMenu() {
    cout << "\n-- Delivery Planner --" << endl;
    for (int i = 0; i < NUM_CITIES; i++) {
        cout << i + 1 << " " << cityNames[i] << endl;
    }
    int from = 0;
    while (from < 1 || from > NUM_CITIES) {
        cout << "Deliver from city: ";
        from = readInt();
        if (from < 1 || from > NUM_CITIES) {
            cout << "Please enter a number from 1 to " << NUM_CITIES << "." << endl;
        }
    }
    int to = 0;
    while (to < 1 || to > NUM_CITIES) {
        cout << "Deliver to city: ";
        to = readInt();
        if (to < 1 || to > NUM_CITIES) {
            cout << "Please enter a number from 1 to " << NUM_CITIES << "." << endl;
        }
    }
    showRoute(from - 1, to - 1);
}

// ----- Shared: store overview and main -----

void storeOverview() {
    int limitedCount = 0;
    int n = catalogue.size();
    for (int i = 0; i < n; i++) {
        if (catalogue[i].limited) {
            limitedCount++;
        }
    }

    int cartPieces = 0;
    int c = cart.size();
    for (int i = 0; i < c; i++) {
        cartPieces = cartPieces + cart[i].quantity;
    }

    cout << "\n===== Store Overview =====" << endl;
    cout << "\nCATALOGUE" << endl;
    cout << left << setw(24) << "  Total products" << ": " << n << endl;
    cout << left << setw(24) << "  Limited products" << ": " << limitedCount << endl;
    cout << "\nLIMITED DROP" << endl;
    cout << left << setw(24) << "  Pieces left" << ": " << limitedStockLeft << endl;
    cout << left << setw(24) << "  Preorders waiting" << ": " << preorderHeap.size() << endl;
    cout << "\nCUSTOMER CART" << endl;
    cout << left << setw(24) << "  Items in cart" << ": " << cartPieces << endl;
    cout << left << setw(24) << "  Cart total" << ": Rs " << (long long)cartTotal() << endl;
}

int main() {
    catalogue = buildCatalogue();
    buildGraph();

    int choice = -1;
    while (choice != 0) {
        cout << "\n===== OtakuMart MAIN MENU =====" << endl;
        cout << "1 View Products" << endl;
        cout << "2 Search Products" << endl;
        cout << "3 Customer Cart" << endl;
        cout << "4 Limited Preorders" << endl;
        cout << "5 Delivery Planner" << endl;
        cout << "6 Store Overview" << endl;
        cout << "7 Sorting Benchmark" << endl;
        cout << "0 Exit" << endl;
        cout << "Choose: ";
        choice = readInt();

        if (choice == 1) {
            viewProductsMenu();
        } else if (choice == 2) {
            searchMenu();
        } else if (choice == 3) {
            cartMenu();
        } else if (choice == 4) {
            preorderMenu();
        } else if (choice == 5) {
            routeMenu();
        } else if (choice == 6) {
            storeOverview();
        } else if (choice == 7) {
            runBenchmark();
        } else if (choice != 0) {
            cout << "Please enter a number from 0 to 7." << endl;
        }
    }

    cout << "Thank you for using OtakuMart!" << endl;
    return 0;
}
