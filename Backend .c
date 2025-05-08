// hotel_takeaway_system.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 100
#define MAX_DESC_LENGTH 200
#define MAX_ADDRESS_LENGTH 300
#define MAX_PHONE_LENGTH 20
#define MAX_PAYMENT_LENGTH 20
#define MAX_ID_LENGTH 20
#define MAX_STATUS_LENGTH 20
#define MAX_ORDERS 100
#define MAX_ITEMS 50

// Data structures
// ---------------

// Menu Item structure
typedef struct MenuItem {
    int id;
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
    double price;
    int vegetarian;
    // hotel_takeaway_system.c (continued)
    struct MenuItem* next;  // For linked list implementation
} MenuItem;

// Category structure
typedef struct Category {
    int id;
    char name[MAX_NAME_LENGTH];
    MenuItem* items;  // Linked list of menu items
    struct Category* next;  // For linked list implementation
} Category;

// Cart Item structure
typedef struct CartItem {
    int itemId;
    char name[MAX_NAME_LENGTH];
    double price;
    int quantity;
    struct CartItem* next;  // For linked list implementation
} CartItem;

// Customer structure
typedef struct Customer {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char paymentMethod[MAX_PAYMENT_LENGTH];
} Customer;

// Order structure
typedef struct Order {
    char id[MAX_ID_LENGTH];
    time_t date;
    Customer customer;
    CartItem* items;  // Linked list of cart items
    double subtotal;
    double tax;
    double delivery;
    double total;
    char status[MAX_STATUS_LENGTH];
    struct Order* left;  // For binary tree implementation
    struct Order* right;  // For binary tree implementation
} Order;

// Queue Node structure
typedef struct QueueNode {
    Order* order;
    struct QueueNode* next;
} QueueNode;

// Order Queue structure
typedef struct OrderQueue {
    QueueNode* front;
    QueueNode* rear;
    int size;
} OrderQueue;

// Stack Node structure
typedef struct StackNode {
    Order* order;
    struct StackNode* next;
} StackNode;

// Order History Stack structure
typedef struct OrderHistoryStack {
    StackNode* top;
    int size;
} OrderHistoryStack;

// Global variables
Category* menuHead = NULL;
Order* orderTreeRoot = NULL;
OrderQueue pendingOrders;
OrderHistoryStack orderHistory;

// Function prototypes
// -------------------

// Menu functions
void initializeMenu();
void addCategory(int id, const char* name);
void addMenuItem(int categoryId, int id, const char* name, const char* description, double price, int vegetarian);
MenuItem* findMenuItem(int id);
void freeMenu();

// Cart functions
CartItem* createCart();
void addToCart(CartItem** cart, int itemId, int quantity);
void removeFromCart(CartItem** cart, int itemId);
void updateCartItemQuantity(CartItem** cart, int itemId, int quantity);
void clearCart(CartItem** cart);
double calculateSubtotal(CartItem* cart);
void freeCart(CartItem** cart);

// Order functions
Order* createOrder(const char* customerId, const char* name, const char* phone, const char* address, 
                  const char* paymentMethod, CartItem* cart);
void generateOrderId(char* buffer);
void insertOrderInTree(Order* order);
Order* findOrderInTree(const char* orderId);
void updateOrderStatus(const char* orderId, const char* status);
void freeOrderTree(Order* root);

// Queue functions
void initializeQueue();
void enqueueOrder(Order* order);
Order* dequeueOrder();
void freeQueue();

// Stack functions
void initializeStack();
void pushOrder(Order* order);
Order* popOrder();
void freeStack();

// Utility functions
void saveDataToFile();
void loadDataFromFile();

// Implementation
// -------------

// Menu functions
void initializeMenu() {
    // Initialize with sample data
    addCategory(1, "Appetizers");
    addMenuItem(1, 101, "Vegetable Spring Rolls", "Crispy spring rolls filled with fresh vegetables", 5.99, 1);
    addMenuItem(1, 102, "Chicken Wings", "Spicy chicken wings served with blue cheese dip", 8.99, 0);
    addMenuItem(1, 103, "Garlic Bread", "Toasted bread with garlic butter and herbs", 4.99, 1);
    
    addCategory(2, "Main Courses");
    addMenuItem(2, 201, "Butter Chicken", "Tender chicken in a rich and creamy tomato sauce", 14.99, 0);
    addMenuItem(2, 202, "Vegetable Biryani", "Fragrant rice cooked with mixed vegetables and aromatic spices", 12.99, 1);
    addMenuItem(2, 203, "Grilled Salmon", "Fresh salmon fillet grilled to perfection with lemon and herbs", 16.99, 0);
    
    addCategory(3, "Desserts");
    addMenuItem(3, 301, "Chocolate Brownie", "Warm chocolate brownie served with vanilla ice cream", 6.99, 1);
    addMenuItem(3, 302, "Fruit Salad", "Fresh seasonal fruits served with a honey drizzle", 5.99, 1);
    
    addCategory(4, "Beverages");
    addMenuItem(4, 401, "Fresh Orange Juice", "Freshly squeezed orange juice", 3.99, 1);
    addMenuItem(4, 402, "Mango Lassi", "Creamy yogurt drink blended with mango", 4.99, 1);
    addMenuItem(4, 403, "Masala Chai", "Traditional Indian spiced tea", 2.99, 1);
}

void addCategory(int id, const char* name) {
    Category* newCategory = (Category*)malloc(sizeof(Category));
    if (!newCategory) {
        printf("Memory allocation failed\n");
        return;
    }
    
    newCategory->id = id;
    strncpy(newCategory->name, name, MAX_NAME_LENGTH - 1);
    newCategory->name[MAX_NAME_LENGTH - 1] = '\0';
    newCategory->items = NULL;
    newCategory->next = NULL;
    
    if (!menuHead) {
        menuHead = newCategory;
    } else {
        Category* current = menuHead;
        while (current->next) {
            current = current->next;
        }
        current->next = newCategory;
    }
}

void addMenuItem(int categoryId, int id, const char* name, const char* description, double price, int vegetarian) {
    Category* category = menuHead;
    while (category && category->id != categoryId) {
        category = category->next;
    }
    
    if (!category) {
        printf("Category not found\n");
        return;
    }
    
    MenuItem* newItem = (MenuItem*)malloc(sizeof(MenuItem));
    if (!newItem) {
        printf("Memory allocation failed\n");
        return;
    }
    
    newItem->id = id;
    strncpy(newItem->name, name, MAX_NAME_LENGTH - 1);
    newItem->name[MAX_NAME_LENGTH - 1] = '\0';
    strncpy(newItem->description, description, MAX_DESC_LENGTH - 1);
    newItem->description[MAX_DESC_LENGTH - 1] = '\0';
    newItem->price = price;
    newItem->vegetarian = vegetarian;
    newItem->next = NULL;
    
    if (!category->items) {
        category->items = newItem;
    } else {
        MenuItem* current = category->items;
        while (current->next) {
            current = current->next;
        }
        current->next = newItem;
    }
}

MenuItem* findMenuItem(int id) {
    Category* category = menuHead;
    while (category) {
        MenuItem* item = category->items;
        while (item) {
            if (item->id == id) {
                return item;
            }
            item = item->next;
        }
        category = category->next;
    }
    return NULL;
}

void freeMenu() {
    Category* currentCategory = menuHead;
    while (currentCategory) {
        MenuItem* currentItem = currentCategory->items;
        while (currentItem) {
            MenuItem* tempItem = currentItem;
            currentItem = currentItem->next;
            free(tempItem);
        }
        Category* tempCategory = currentCategory;
        currentCategory = currentCategory->next;
        free(tempCategory);
    }
    menuHead = NULL;
}

// Cart functions
CartItem* createCart() {
    return NULL;  // Empty cart
}

void addToCart(CartItem** cart, int itemId, int quantity) {
    MenuItem* menuItem = findMenuItem(itemId);
    if (!menuItem) {
        printf("Menu item not found\n");
        return;
    }
    
    // Check if item is already in cart
    CartItem* current = *cart;
    while (current) {
        if (current->itemId == itemId) {
            current->quantity += quantity;
            return;
        }
        current = current->next;
    }
    
    // If not in cart, add new item
    CartItem* newItem = (CartItem*)malloc(sizeof(CartItem));
    if (!newItem) {
        printf("Memory allocation failed\n");
        return;
    }
    
    newItem->itemId = itemId;
    strncpy(newItem->name, menuItem->name, MAX_NAME_LENGTH - 1);
    newItem->name[MAX_NAME_LENGTH - 1] = '\0';
    newItem->price = menuItem->price;
    newItem->quantity = quantity;
    newItem->next = *cart;
    *cart = newItem;
}

void removeFromCart(CartItem** cart, int itemId) {
    if (!*cart) {
        return;
    }
    
    CartItem* current = *cart;
    CartItem* prev = NULL;
    
    while (current) {
        if (current->itemId == itemId) {
            if (prev) {
                prev->next = current->next;
            } else {
                *cart = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void updateCartItemQuantity(CartItem** cart, int itemId, int quantity) {
    CartItem* current = *cart;
    
    while (current) {
        if (current->itemId == itemId) {
            if (quantity <= 0) {
                removeFromCart(cart, itemId);
            } else {
                current->quantity = quantity;
            }
            return;
        }
        current = current->next;
    }
}

void clearCart(CartItem** cart) {
    while (*cart) {
        CartItem* temp = *cart;
        *cart = (*cart)->next;
        free(temp);
    }
}

double calculateSubtotal(CartItem* cart) {
    double subtotal = 0.0;
    CartItem* current = cart;
    
    while (current) {
        subtotal += current->price * current->quantity;
        current = current->next;
    }
    
    return subtotal;
}

void freeCart(CartItem** cart) {
    clearCart(cart);
}

// Order functions
Order* createOrder(const char* customerId, const char* name, const char* phone, const char* address, 
                  const char* paymentMethod, CartItem* cart) {
    if (!cart) {
        printf("Cart is empty\n");
        return NULL;
    }
    
    Order* newOrder = (Order*)malloc(sizeof(Order));
    if (!newOrder) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    
    generateOrderId(newOrder->id);
    newOrder->date = time(NULL);
    
    strncpy(newOrder->customer.name, name, MAX_NAME_LENGTH - 1);
    newOrder->customer.name[MAX_NAME_LENGTH - 1] = '\0';
    
    strncpy(newOrder->customer.phone, phone, MAX_PHONE_LENGTH - 1);
    newOrder->customer.phone[MAX_PHONE_LENGTH - 1] = '\0';
    
    strncpy(newOrder->customer.address, address, MAX_ADDRESS_LENGTH - 1);
    newOrder->customer.address[MAX_ADDRESS_LENGTH - 1] = '\0';
    
    strncpy(newOrder->customer.paymentMethod, paymentMethod, MAX_PAYMENT_LENGTH - 1);
    newOrder->customer.paymentMethod[MAX_PAYMENT_LENGTH - 1] = '\0';
    
    // Copy cart items
    newOrder->items = NULL;
    CartItem* currentCart = cart;
    CartItem** currentOrderItem = &(newOrder->items);
    
    while (currentCart) {
        *currentOrderItem = (CartItem*)malloc(sizeof(CartItem));
        if (!*currentOrderItem) {
            printf("Memory allocation failed\n");
            // Clean up already allocated memory
            CartItem* tempItem = newOrder->items;
            while (tempItem) {
                CartItem* next = tempItem->next;
                free(tempItem);
                tempItem = next;
            }
            free(newOrder);
            return NULL;
        }
        
        (*currentOrderItem)->itemId = currentCart->itemId;
        strncpy((*currentOrderItem)->name, currentCart->name, MAX_NAME_LENGTH - 1);
        (*currentOrderItem)->name[MAX_NAME_LENGTH - 1] = '\0';
        (*currentOrderItem)->price = currentCart->price;
        (*currentOrderItem)->quantity = currentCart->quantity;
        (*currentOrderItem)->next = NULL;
        
        currentCart = currentCart->next;
        currentOrderItem = &((*currentOrderItem)->next);
    }
    
    newOrder->subtotal = calculateSubtotal(newOrder->items);
    newOrder->tax = newOrder->subtotal * 0.07;  // 7% tax
    newOrder->delivery = 2.00;  // Fixed delivery fee
    newOrder->total = newOrder->subtotal + newOrder->tax + newOrder->delivery;
    
    strcpy(newOrder->status, "pending");
    
    newOrder->left = NULL;
    newOrder->right = NULL;
    
    // Add to order tree
    insertOrderInTree(newOrder);
    
    // Add to pending orders queue
    enqueueOrder(newOrder);
    
    // Add to order history stack
    pushOrder(newOrder);
    
    return newOrder;
}

void generateOrderId(char* buffer) {
    // Generate a unique order ID (RH + timestamp)
    sprintf(buffer, "RH%ld", (long)time(NULL) % 1000000);
}

void insertOrderInTree(Order* order) {
    if (!orderTreeRoot) {
        orderTreeRoot = order;
        return;
    }
    
    Order* current = orderTreeRoot;
    Order* parent = NULL;
    
    while (current) {
        parent = current;
        if (strcmp(order->id, current->id) < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    if (strcmp(order->id, parent->id) < 0) {
        parent->left = order;
    } else {
        parent->right = order;
    }
}

Order* findOrderInTree(const char* orderId) {
    Order* current = orderTreeRoot;
    
    while (current) {
        int cmp = strcmp(orderId, current->id);
        if (cmp == 0) {
            return current;
        } else if (cmp < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    return NULL;
}

void updateOrderStatus(const char* orderId, const char* status) {
    Order* order = findOrderInTree(orderId);
    if (order) {
        strncpy(order->status, status, MAX_STATUS_LENGTH - 1);
        order->status[MAX_STATUS_LENGTH - 1] = '\0';
    }
}

void freeOrderTree(Order* root) {
    if (!root) {
        return;
    }
    
    freeOrderTree(root->left);
    freeOrderTree(root->right);
    
    // Free items in the order
    CartItem* currentItem = root->items;
    while (currentItem) {
        CartItem* temp = currentItem;
        currentItem = currentItem->next;
        free(temp);
    }
    
    free(root);
}

// Queue functions
void initializeQueue() {
    pendingOrders.front = NULL;
    pendingOrders.rear = NULL;
    pendingOrders.size = 0;
}

void enqueueOrder(Order* order) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (!newNode) {
        printf("Memory allocation failed\n");
        return;
    }
    
    newNode->order = order;
    newNode->next = NULL;
    
    if (pendingOrders.rear == NULL) {
        pendingOrders.front = newNode;
        pendingOrders.rear = newNode;
    } else {
        pendingOrders.rear->next = newNode;
        pendingOrders.rear = newNode;
    }
    
    pendingOrders.size++;
}

Order* dequeueOrder() {
    if (pendingOrders.front == NULL) {
        return NULL;
    }
    
    QueueNode* temp = pendingOrders.front;
    Order* order = temp->order;
    
    pendingOrders.front = pendingOrders.front->next;
    if (pendingOrders.front == NULL) {
        pendingOrders.rear = NULL;
    }
    
    free(temp);
    pendingOrders.size--;
    
    return order;
}

void freeQueue() {
    while (pendingOrders.front) {
        QueueNode* temp = pendingOrders.front;
        pendingOrders.front = pendingOrders.front->next;
        free(temp);
    }
    pendingOrders.rear = NULL;
    pendingOrders.size = 0;
}

// Stack functions
void initializeStack() {
    orderHistory.top = NULL;
    orderHistory.size = 0;
}

void pushOrder(Order* order) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (!newNode) {
        printf("Memory allocation failed\n");
        return;
    }
    
    newNode->order = order;
    newNode->next = orderHistory.top;
    orderHistory.top = newNode;
    orderHistory.size++;
}

Order* popOrder() {
    if (orderHistory.top == NULL) {
        return NULL;
    }
    
    StackNode* temp = orderHistory.top;
    Order* order = temp->order;
    
    orderHistory.top = orderHistory.top->next;
    free(temp);
    orderHistory.size--;
    
    return order;
}

void freeStack() {
    while (orderHistory.top) {
        StackNode* temp = orderHistory.top;
        orderHistory.top = orderHistory.top->next;
        free(temp);
    }
    orderHistory.size = 0;
}

// File I/O functions
void saveDataToFile() {
    // Save menu data
    FILE* menuFile = fopen("menu_data.txt", "w");
    if (menuFile) {
        Category* category = menuHead;
        while (category) {
            fprintf(menuFile, "CATEGORY,%d,%s\n", category->id, category->name);
            
            MenuItem* item = category->items;
            while (item) {
                fprintf(menuFile, "ITEM,%d,%d,%s,%s,%.2f,%d\n", 
                        category->id, item->id, item->name, item->description, item->price, item->vegetarian);
                item = item->next;
            }
            
            category = category->next;
        }
        fclose(menuFile);
    }
    
    // Save order data (simplified - in a real application we'd need to traverse the tree)
    FILE* orderFile = fopen("order_data.txt", "w");
    if (orderFile) {
        // We would need a function to traverse the order tree here
        // For simplicity, not implemented
        fclose(orderFile);
    }
}

void loadDataFromFile() {
    // Load menu data
    FILE* menuFile = fopen("menu_data.txt", "r");
    if (menuFile) {
        char line[512];
        char type[20];
        
        while (fgets(line, sizeof(line), menuFile)) {
            line[strcspn(line, "\n")] = 0;  // Remove newline
            
            if (sscanf(line, "%[^,]", type) == 1) {
                if (strcmp(type, "CATEGORY") == 0) {
                    int id;
                    char name[MAX_NAME_LENGTH];
                    if (sscanf(line, "%*[^,],%d,%[^\n]", &id, name) == 2) {
                        addCategory(id, name);
                    }
                } else if (strcmp(type, "ITEM") == 0) {
                    int categoryId, id, vegetarian;
                    char name[MAX_NAME_LENGTH], desc[MAX_DESC_LENGTH];
                    double price;
                    
                    char* token = strtok(line, ",");  // Skip "ITEM"
                    token = strtok(NULL, ",");        // Get categoryId
                    categoryId = atoi(token);
                    token = strtok(NULL, ",");        // Get id
                    id = atoi(token);
                    token = strtok(NULL, ",");        // Get name
                    strcpy(name, token);
                    token = strtok(NULL, ",");        // Get description
                    strcpy(desc, token);
                    token = strtok(NULL, ",");        // Get price
                    price = atof(token);
                    token = strtok(NULL, ",");        // Get vegetarian
                    vegetarian = atoi(token);
                    
                    addMenuItem(categoryId, id, name, desc, price, vegetarian);
                }
            }
        }
        fclose(menuFile);
    }
    
    // Load order data (not implemented for simplicity)
}
// Function to retrieve all categories and menu items as a JSON string
char* getAllCategoriesAndMenuItems() {
    static char response[8192];  // Static buffer to hold the response
    memset(response, 0, sizeof(response));  // Clear the buffer
    strcpy(response, "[");
    
    Category* currentCategory = menuHead;
    int first_category = 1;
    
    while (currentCategory != NULL) {
        if (!first_category) {
            strcat(response, ",");
        }
        first_category = 0;
        
        char buffer[512];
        sprintf(buffer, "{\"id\":%d,\"name\":\"%s\",\"items\":[", 
                currentCategory->id, currentCategory->name);
        strcat(response, buffer);
        
        MenuItem* currentItem = currentCategory->items;
        int first_item = 1;
        
        while (currentItem != NULL) {
            if (!first_item) {
                strcat(response, ",");
            }
            first_item = 0;
            
            memset(buffer, 0, sizeof(buffer));
            sprintf(buffer, "{\"id\":%d,\"name\":\"%s\",\"description\":\"%s\",\"price\":%.2f,\"vegetarian\":%s}",
                    currentItem->id, currentItem->name, currentItem->description, 
                    currentItem->price, currentItem->vegetarian ? "true" : "false");
            strcat(response, buffer);
            
            currentItem = currentItem->next;
        }
        
        strcat(response, "]}");
        currentCategory = currentCategory->next;
    }
    
    strcat(response, "]");
    return response;
}

// Function to find a menu item by ID
MenuItem* findMenuItemById(int itemId) {
    Category* currentCategory = menuHead;
    
    while (currentCategory != NULL) {
        MenuItem* currentItem = currentCategory->items;
        
        while (currentItem != NULL) {
            if (currentItem->id == itemId) {
                return currentItem;
            }
            currentItem = currentItem->next;
        }
        
        currentCategory = currentCategory->next;
    }
    
    return NULL;  // Item not found
}

// Function to retrieve a specific menu item by ID as a JSON string
char* getMenuItemById(int itemId) {
    static char response[512];  // Static buffer to hold the response
    memset(response, 0, sizeof(response));
    
    MenuItem* item = findMenuItemById(itemId);
    if (item != NULL) {
        sprintf(response, "{\"id\":%d,\"name\":\"%s\",\"description\":\"%s\",\"price\":%.2f,\"vegetarian\":%s}",
                item->id, item->name, item->description, item->price, item->vegetarian ? "true" : "false");
        return response;
    }
    
    strcpy(response, "{\"error\":\"Menu item not found\"}");
    return response;
}

// Function to find an order by ID 
Order* findOrderById(const char* orderId) {
    // This function assumes there's a way to search for orders by ID
    // If you're using a binary search tree, you might have a function like:
    return findOrderInTree(orderId);
    
    // If you're using a linked list or array, you'll need to implement a search
}

// Function to retrieve a specific order by ID as a JSON string
char* getOrderById(const char* orderId) {
    static char response[2048];  // Static buffer to hold the response
    memset(response, 0, sizeof(response));
    
    Order* order = findOrderById(orderId);
    if (order != NULL) {
        sprintf(response, "{\"id\":\"%s\",\"customer\":{\"name\":\"%s\",\"phone\":\"%s\",\"address\":\"%s\",\"payment\":\"%s\"},\"status\":\"%s\",\"total\":%.2f}",
                order->id, order->customer.name, order->customer.phone, 
                order->customer.address, order->customer.paymentMethod,
                order->status, order->total);
        return response;
    }
    
    strcpy(response, "{\"error\":\"Order not found\"}");
    return response;
}

// Function to retrieve all orders as a JSON string
// Helper function to append an order to JSON
void appendOrderToJson(Order* order, char* response, int* first_order) {
    if (order == NULL) return;

    if (!*first_order) {
        strcat(response, ",");
    }
    *first_order = 0;

    char buffer[1024];
    sprintf(buffer, "{\"id\":\"%s\",\"customer\":{\"name\":\"%s\",\"status\":\"%s\",\"total\":%.2f}}",
            order->id, order->customer.name, order->status, order->total);
    strcat(response, buffer);
}

void traverseOrders(Order* root, char* response, int* first_order) {
    if (root == NULL) return;
    traverseOrders(root->left, response, first_order);
    appendOrderToJson(root, response, first_order);
    traverseOrders(root->right, response, first_order);
}

char* getAllOrders() {
    static char response[8192];  // Static buffer to hold the response
    memset(response, 0, sizeof(response));
    strcpy(response, "[");

    int first_order = 1;

    traverseOrders(orderTreeRoot, response, &first_order);
    strcat(response, "]");
    return response;
}

// Main function for testing
int main() {
    // Initialize data structures
    initializeMenu();
    initializeQueue();
    initializeStack();
    
    printf("Rishab's Hotel Takeaway System Backend\n");
    printf("--------------------------------------\n");
    
    // Example usage:
    // Create a cart
    CartItem* cart = createCart();
    
    // Add items to cart
    addToCart(&cart, 101, 2);  // 2 Vegetable Spring Rolls
    addToCart(&cart, 202, 1);  // 1 Vegetable Biryani
    addToCart(&cart, 403, 3);  // 3 Masala Chai
    
    // Calculate subtotal
    double subtotal = calculateSubtotal(cart);
    printf("Cart subtotal: $%.2f\n", subtotal);
    
    // Create an order
    Order* order = createOrder("cust123", "John Doe", "123-456-7890", "123 Main St, Anytown", "cash", cart);
    if (order) {
        printf("Order created: %s\n", order->id);
        printf("Order total: $%.2f\n", order->total);
    }
    
    // Clear cart
    clearCart(&cart);
    
    // Update order status
    updateOrderStatus(order->id, "delivered");
    
    // Save data
    saveDataToFile();
    
    // Clean up
    freeQueue();
    freeStack();
    freeOrderTree(orderTreeRoot);
    freeMenu();
    
    return 0;
}