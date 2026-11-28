#include <iostream>
#include <string>
using namespace std;

struct node {
    int id;
    string name;
    string condition;
    struct node* next;
};
struct node* head = NULL;

struct node* insertatend(int id, string name) {
    struct node* lk = new node;
    lk->id = id;
    lk->name = name;
    lk->condition = "Not Inspected";
    lk->next = NULL;

    if (head == NULL) {
        head = lk;
        return lk;
    }
    struct node* linkedlist = head;
    while (linkedlist->next != NULL)
        linkedlist = linkedlist->next;

    linkedlist->next = lk;
    return lk;
}

void deletenode(int key) {
    struct node* temp = head, * prev = NULL;

    if (temp != NULL && temp->id == key) {
        head = temp->next;
        delete temp;
        return;
    }
    while (temp != NULL && temp->id != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return;

    prev->next = temp->next;
    delete temp;
}

int listsize() {
    int count = 0;
    struct node* p = head;
    while (p != NULL) {
        count++;
        p = p->next;
    }
    return count;
}

void printRecord(struct node* p) {
    cout << "  ID: " << p->id << "  |  Name: " << p->name
         << "  |  Condition: " << p->condition << endl;
}

void printList() {
    if (head == NULL) {
        cout << "No equipment records.\n";
        return;
    }
    struct node* p = head;
    while (p != NULL) {
        printRecord(p);
        p = p->next;
    }
    cout << "Total equipment: " << listsize() << endl;
}

int searchlist(string key) {
    int found = 0;
    struct node* temp = head;
    while (temp != NULL) {
        if (temp->name == key) {
            printRecord(temp);
            found++;
        }
        temp = temp->next;
    }
    return found;
}

int showByCondition(string cond) {
    int found = 0;
    struct node* temp = head;
    while (temp != NULL) {
        if (temp->condition == cond) {
            printRecord(temp);
            found++;
        }
        temp = temp->next;
    }
    return found;
}

struct Node {
    int data;
    struct node* record;
    struct Node* left, * right;
    Node(int data, struct node* record) {
        this->data = data;
        this->record = record;
        left = right = NULL;
    }
};
Node* root = nullptr;

Node* insert(Node* root, int key, struct node* record) {
    if (root == nullptr)
        return new Node(key, record);

    if (key < root->data)
        root->left = insert(root->left, key, record);
    else
        root->right = insert(root->right, key, record);

    return root;
}

Node* search(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (root->data == key) return root;

    if (key > root->data)
        return search(root->right, key);
    else
        return search(root->left, key);
}

Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr)
        curr = curr->left;
    return curr;
}

Node* delNode(Node* root, int x) {
    if (root == nullptr)
        return root;

    if (root->data > x)
        root->left = delNode(root->left, x);
    else if (root->data < x)
        root->right = delNode(root->right, x);
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* succ = getSuccessor(root);
        root->data = succ->data;
        root->record = succ->record;
        root->right = delNode(root->right, succ->data);
    }
    return root;
}

void inorderTraversal(Node* node) {
    if (node == NULL)
        return;
    inorderTraversal(node->left);
    cout << node->data << " ";
    inorderTraversal(node->right);
}

void preorderTraversal(Node* node) {
    if (node == NULL)
        return;
    cout << node->data << " ";
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

void postorderTraversal(Node* node) {
    if (node == NULL)
        return;
    postorderTraversal(node->left);
    postorderTraversal(node->right);
    cout << node->data << " ";
}

const int queueSize = 5;
int queueArr[queueSize];
int front = -1, rear = -1;

bool isFull() {
    return (rear == queueSize - 1);
}

bool isEmpty() {
    return (front == -1 || front > rear);
}

void enqueue(int val) {
    if (isFull()) {
        cout << "Queue is Full (Overflow)\n";
        return;
    }
    if (front == -1)
        front = 0;
    rear++;
    queueArr[rear] = val;
    cout << "Equipment " << val << " added to the inspection queue.\n";
}

int dequeue() {
    if (isEmpty()) {
        cout << "Queue is Empty (Underflow)\n";
        return -1;
    }
    int val = queueArr[front];
    front++;
    if (front > rear) {
        front = rear = -1;
    }
    return val;
}

int peek() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return -1;
    }
    return queueArr[front];
}

int size() {
    if (isEmpty())
        return 0;
    return (rear - front + 1);
}

bool inQueue(int id) {
    if (isEmpty()) return false;
    for (int i = front; i <= rear; i++)
        if (queueArr[i] == id) return true;
    return false;
}

void display() {
    if (isEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }
    cout << "Queue elements (front -> rear): ";
    for (int i = front; i <= rear; i++) {
        cout << queueArr[i] << " ";
    }
    cout << endl;
}

struct result {
    int id;
    string oldCondition;
    string newCondition;
};
result stackArr[100];
int n = 100;
int top = -1;

bool stackEmpty() {
    return top == -1;
}

bool stackFull() {
    return top == n - 1;
}

int stackSize() {
    return top + 1;
}

void push(result value) {
    if (stackFull()) {
        cout << "Stack Overflow! Cannot push element.\n";
    } else {
        top++;
        stackArr[top] = value;
    }
}

result pop() {
    result r = stackArr[top];
    top--;
    return r;
}

void displayStack() {
    if (stackEmpty()) {
        cout << "Stack is empty.\n";
    } else {
        cout << "Inspection results (top to bottom):\n";
        for (int i = top; i >= 0; i--) {
            cout << "  Equipment " << stackArr[i].id << ": "
                 << stackArr[i].oldCondition << " -> " << stackArr[i].newCondition << "\n";
        }
    }
}

void sortLinkedList() {
    struct node* current = head, * index = NULL;
    if (head == NULL) {
        cout << "No equipment to sort.\n";
        return;
    }
    while (current != NULL) {
        index = current->next;
        while (index != NULL) {
            if (current->name > index->name) {
                int tempId = current->id;
                string tempName = current->name;
                string tempCond = current->condition;

                current->id = index->id;
                current->name = index->name;
                current->condition = index->condition;

                index->id = tempId;
                index->name = tempName;
                index->condition = tempCond;
            }
            index = index->next;
        }
        current = current->next;
    }
    struct node* p = head;
    while (p != NULL) {
        search(root, p->id)->record = p;
        p = p->next;
    }
}

int readNumber() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Enter a number: ";
    }
    return x;
}

void addEquipment(int id, string name) {
    if (id <= 0) {
        cout << "ID must be a positive number.\n";
        return;
    }
    if (search(root, id) != nullptr) {
        cout << "Duplicate ID! Equipment " << id << " already exists.\n";
        return;
    }
    struct node* rec = insertatend(id, name);
    root = insert(root, id, rec);
    cout << "Equipment " << id << " (" << name << ") added.\n";
}

void deleteEquipment(int id) {
    if (search(root, id) == nullptr) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    if (inQueue(id)) {
        cout << "Cannot delete: equipment " << id << " is waiting for inspection.\n";
        return;
    }
    root = delNode(root, id);
    deletenode(id);
    cout << "Equipment " << id << " deleted.\n";
}

void updateEquipment(int id) {
    Node* b = search(root, id);
    if (b == nullptr) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    cout << "Enter new name: ";
    cin >> b->record->name;
    cout << "Equipment " << id << " updated (ID stays the same).\n";
}

void findById(int id) {
    Node* b = search(root, id);
    if (b == nullptr)
        cout << "Equipment " << id << " not found.\n";
    else
        printRecord(b->record);
}

void sendForInspection(int id) {
    if (search(root, id) == nullptr) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    if (inQueue(id)) {
        cout << "Equipment " << id << " is already in the queue.\n";
        return;
    }
    enqueue(id);
}

void inspectNext() {
    if (isEmpty()) {
        cout << "No equipment waiting for inspection.\n";
        return;
    }
    int id = dequeue();
    Node* b = search(root, id);
    cout << "Inspecting:\n";
    printRecord(b->record);

    int c = 0;
    while (c < 1 || c > 3) {
        cout << "Result: 1. Good  2. Needs Repair  3. Damaged : ";
        c = readNumber();
    }
    result r;
    r.id = id;
    r.oldCondition = b->record->condition;
    if (c == 1) r.newCondition = "Good";
    if (c == 2) r.newCondition = "Needs Repair";
    if (c == 3) r.newCondition = "Damaged";

    b->record->condition = r.newCondition;
    push(r);
    cout << "Equipment " << id << " is now: " << r.newCondition << endl;
}

void showLastResult() {
    if (stackEmpty()) {
        cout << "Stack is empty. No inspections yet.\n";
        return;
    }
    cout << "Last result (top): Equipment " << stackArr[top].id << ": "
         << stackArr[top].oldCondition << " -> " << stackArr[top].newCondition << endl;
}

void undoLastInspection() {
    if (stackEmpty()) {
        cout << "Stack Underflow! Nothing to undo.\n";
        return;
    }
    result r = pop();
    Node* b = search(root, r.id);
    if (b == nullptr) {
        cout << "Equipment " << r.id << " was deleted. Nothing to undo.\n";
        return;
    }
    b->record->condition = r.oldCondition;
    cout << "Undo: Equipment " << r.id << " is back to: " << r.oldCondition << endl;
    if (!inQueue(r.id))
        enqueue(r.id);
}

void showTraversals() {
    if (root == nullptr) {
        cout << "Tree is empty.\n";
        return;
    }
    cout << "Inorder   : ";
    inorderTraversal(root);
    cout << endl;
    cout << "Preorder  : ";
    preorderTraversal(root);
    cout << endl;
    cout << "Postorder : ";
    postorderTraversal(root);
    cout << endl;
}

void needsAttention() {
    cout << "--- Needs Repair ---\n";
    if (showByCondition("Needs Repair") == 0)
        cout << "  none\n";
    cout << "--- Damaged ---\n";
    if (showByCondition("Damaged") == 0)
        cout << "  none\n";
}

void loadSampleData() {
    addEquipment(50, "Treadmill");
    addEquipment(30, "Football");
    addEquipment(70, "TennisRacket");
    addEquipment(20, "Basketball");
    addEquipment(40, "Dumbbell");
    addEquipment(60, "VolleyballNet");
    addEquipment(80, "RowingMachine");
}

int main() {
    int choice, id;
    string name;

    do {
        cout << "\n===== Sports Equipment Inspection System =====\n";
        cout << "1.  Add equipment\n";
        cout << "2.  Delete equipment\n";
        cout << "3.  Update equipment name\n";
        cout << "4.  Find equipment by ID (BST)\n";
        cout << "5.  Find equipment by name (linear search)\n";
        cout << "6.  Display all equipment (linked list)\n";
        cout << "7.  Send equipment for inspection (enqueue)\n";
        cout << "8.  Inspect next equipment (dequeue + push)\n";
        cout << "9.  Display inspection queue\n";
        cout << "10. Show last inspection result (peek)\n";
        cout << "11. Undo last inspection (pop)\n";
        cout << "12. Display inspection history (stack)\n";
        cout << "13. BST traversals (inorder / preorder / postorder)\n";
        cout << "14. Sort equipment by name\n";
        cout << "15. Equipment needing attention\n";
        cout << "16. Sizes of all structures\n";
        cout << "17. Load sample data\n";
        cout << "18. Exit\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            cout << "Enter ID: ";
            id = readNumber();
            cout << "Enter name: ";
            cin >> name;
            addEquipment(id, name);
            break;
        case 2:
            cout << "Enter ID to delete: ";
            id = readNumber();
            deleteEquipment(id);
            break;
        case 3:
            cout << "Enter ID to update: ";
            id = readNumber();
            updateEquipment(id);
            break;
        case 4:
            cout << "Enter ID: ";
            id = readNumber();
            findById(id);
            break;
        case 5:
            cout << "Enter name: ";
            cin >> name;
            if (searchlist(name) == 0)
                cout << "Element is not present in the list.\n";
            break;
        case 6:
            printList();
            break;
        case 7:
            cout << "Enter ID to send for inspection: ";
            id = readNumber();
            sendForInspection(id);
            break;
        case 8:
            inspectNext();
            break;
        case 9:
            display();
            break;
        case 10:
            showLastResult();
            break;
        case 11:
            undoLastInspection();
            break;
        case 12:
            displayStack();
            break;
        case 13:
            showTraversals();
            break;
        case 14:
            sortLinkedList();
            printList();
            break;
        case 15:
            needsAttention();
            break;
        case 16:
            cout << "Linked List : " << listsize() << " equipment\n";
            cout << "Queue       : " << size() << " / " << queueSize << " waiting";
            if (isFull()) cout << " (FULL)";
            if (!isEmpty()) cout << " | next: " << peek();
            cout << endl;
            cout << "Stack       : " << stackSize() << " results\n";
            if (root == nullptr)
                cout << "BST         : empty\n";
            else
                cout << "BST         : not empty\n";
            break;
        case 17:
            loadSampleData();
            break;
        case 18:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid Choice! Please try again.\n";
        }
    } while (choice != 18);

    return 0;
}
