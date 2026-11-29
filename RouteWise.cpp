#include <iostream>
#include <string>
#include <iomanip>
using namespace std;



const int HASH_SIZE = 1009;
const int MAX_LOCATIONS = 50;
const int INF = 1000000000;

enum DeliveryStatus { REGISTERED, PENDING, IN_TRANSIT, DELIVERED };

string statusName(DeliveryStatus s)
{
    if (s == REGISTERED)
        return "Registered";
    if (s == PENDING)
        return "Pending";
    if (s == IN_TRANSIT)
        return "In Transit";
    return "Delivered";
}


// Recordss

struct Customer
{
    int id;
    string name;
    string phone;
    string address;
    Customer* next;

    Customer(int i, string n, string p, string a)
    {
        id = i;
        name = n;
        phone = p;
        address = a;
        next = NULL;
    }
};

struct Parcel
{
    string trackingID;
    int customerID;
    string source;
    string destination;
    float weight;
    int priority;            // 1 (low) to 10 (high)
    DeliveryStatus status;
    int arrivalNumber;       // used to break ties between equal prioritie
    Parcel* next;

    Parcel(string t, int c, string s, string d, float w, int pr)
    {
        trackingID = t;
        customerID = c;
        source = s;
        destination = d;
        weight = w;
        priority = pr;
        status = REGISTERED;
        arrivalNumber = 0;
        next = NULL;
    }
};

// ------------------------------------------------------------
// Customer list (singly linked list)
// ------------------------------------------------------------
class CustomerManager
{
    Customer* head;

public:
    CustomerManager()
    {
        head = NULL;
    }

    ~CustomerManager()
    {
        while (head != NULL)
        {
            Customer* temp = head;
            head = head->next;
            delete temp;
        }
    }

    Customer* find(int id)
    {
        Customer* p = head;
        while (p != NULL)
        {
            if (p->id == id)
                return p;
            p = p->next;
        }
        return NULL;
    }

    bool add(int id, string name, string phone, string address)
    {
        if (find(id) != NULL)
            return false;

        Customer* n = new Customer(id, name, phone, address);
        n->next = head;
        head = n;
        return true;
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "No customers registered.\n";
            return;
        }

        cout << "\nCUSTOMERS\n";
        Customer* p = head;
        while (p != NULL)
        {
            cout << "ID: " << p->id << " | " << p->name << " | "
                << p->phone << " | " << p->address << "\n";
            p = p->next;
        }
    }

    int count()
    {
        int n = 0;
        Customer* p = head;
        while (p != NULL)
        {
            n++;
            p = p->next;
        }
        return n;
    }
};

// Hash table with linear probing
// state: 0 = empty, 1 = occupied, 2 = deleted

class HashTable
{
    struct Entry
    {
        string key;
        Parcel* value;
        int state;

        Entry()
        {
            value = NULL;
            state = 0;
        }
    };

    Entry table[HASH_SIZE];

    int hashFunction(string key)
    {
        int h = 0;
        int length = key.length();
        for (int i = 0; i < length; i++)
        {
            h = (h * 31 + key[i]) % HASH_SIZE;
        }
        if (h < 0)
            h = -h;
        return h;
    }

public:
    bool insert(Parcel* p)
    {
        int start = hashFunction(p->trackingID);

        for (int i = 0; i < HASH_SIZE; i++)
        {
            int index = (start + i) % HASH_SIZE;

            if (table[index].state != 1)
            {
                table[index].key = p->trackingID;
                table[index].value = p;
                table[index].state = 1;
                return true;
            }
        }
        return false;    // table is full
    }

    Parcel* search(string key)
    {
        int start = hashFunction(key);

        for (int i = 0; i < HASH_SIZE; i++)
        {
            int index = (start + i) % HASH_SIZE;

            if (table[index].state == 0)
                return NULL;

            if (table[index].state == 1 && table[index].key == key)
                return table[index].value;
        }
        return NULL;
    }

    bool remove(string key)
    {
        int start = hashFunction(key);

        for (int i = 0; i < HASH_SIZE; i++)
        {
            int index = (start + i) % HASH_SIZE;

            if (table[index].state == 0)
                return false;

            if (table[index].state == 1 && table[index].key == key)
            {
                table[index].state = 2;
                table[index].value = NULL;
                return true;
            }
        }
        return false;
    }
};


// Binary Search Tree (ordered by tracking ID)


class ParcelBST
{
    struct Node
    {
        Parcel* parcel;
        Node* left;
        Node* right;

        Node(Parcel* p)
        {
            parcel = p;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    Node* insertNode(Node* r, Parcel* p)
    {
        if (r == NULL)
            return new Node(p);

        if (p->trackingID < r->parcel->trackingID)
            r->left = insertNode(r->left, p);
        else if (p->trackingID > r->parcel->trackingID)
            r->right = insertNode(r->right, p);

        return r;
    }

    Parcel* searchNode(Node* r, string id)
    {
        if (r == NULL)
            return NULL;

        if (id == r->parcel->trackingID)
            return r->parcel;

        if (id < r->parcel->trackingID)
            return searchNode(r->left, id);

        return searchNode(r->right, id);
    }

    int heightNode(Node* r)
    {
        if (r == NULL)
            return 0;

        int leftHeight = heightNode(r->left);
        int rightHeight = heightNode(r->right);

        if (leftHeight > rightHeight)
            return leftHeight + 1;
        return rightHeight + 1;
    }

    void inorderNode(Node* r)
    {
        if (r == NULL)
            return;

        inorderNode(r->left);
        cout << r->parcel->trackingID << " ";
        inorderNode(r->right);
    }

    void destroy(Node* r)
    {
        if (r == NULL)
            return;

        destroy(r->left);
        destroy(r->right);
        delete r;
    }

public:
    ParcelBST()
    {
        root = NULL;
    }

    ~ParcelBST()
    {
        destroy(root);
    }

    void insert(Parcel* p)
    {
        root = insertNode(root, p);
    }

    Parcel* search(string id)
    {
        return searchNode(root, id);
    }

    int height()
    {
        return heightNode(root);
    }

    void display()
    {
        if (root == NULL)
            cout << "BST is empty.";
        else
            inorderNode(root);
        cout << "\n";
    }
};


// AVL Tree (self-balancing BST)

class ParcelAVL
{
    struct Node
    {
        Parcel* parcel;
        Node* left;
        Node* right;
        int height;

        Node(Parcel* p)
        {
            parcel = p;
            left = NULL;
            right = NULL;
            height = 1;
        }
    };

    Node* root;

    int getHeight(Node* n)
    {
        if (n == NULL)
            return 0;
        return n->height;
    }

    int bigger(int a, int b)
    {
        if (a > b)
            return a;
        return b;
    }

    int getBalance(Node* n)
    {
        if (n == NULL)
            return 0;
        return getHeight(n->left) - getHeight(n->right);
    }

    Node* rotateRight(Node* y)
    {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + bigger(getHeight(y->left), getHeight(y->right));
        x->height = 1 + bigger(getHeight(x->left), getHeight(x->right));

        return x;
    }

    Node* rotateLeft(Node* x)
    {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + bigger(getHeight(x->left), getHeight(x->right));
        y->height = 1 + bigger(getHeight(y->left), getHeight(y->right));

        return y;
    }

    Node* insertNode(Node* n, Parcel* p)
    {
        if (n == NULL)
            return new Node(p);

        if (p->trackingID < n->parcel->trackingID)
            n->left = insertNode(n->left, p);
        else if (p->trackingID > n->parcel->trackingID)
            n->right = insertNode(n->right, p);
        else
            return n;    // duplicate

        n->height = 1 + bigger(getHeight(n->left), getHeight(n->right));

        int balance = getBalance(n);

        // Left-Left case
        if (balance > 1 && p->trackingID < n->left->parcel->trackingID)
            return rotateRight(n);

        // Right-Right case
        if (balance < -1 && p->trackingID > n->right->parcel->trackingID)
            return rotateLeft(n);

        // Left-Right case
        if (balance > 1 && p->trackingID > n->left->parcel->trackingID)
        {
            n->left = rotateLeft(n->left);
            return rotateRight(n);
        }

        // Right-Left case
        if (balance < -1 && p->trackingID < n->right->parcel->trackingID)
        {
            n->right = rotateRight(n->right);
            return rotateLeft(n);
        }

        return n;
    }

    Parcel* searchNode(Node* n, string id)
    {
        if (n == NULL)
            return NULL;

        if (id == n->parcel->trackingID)
            return n->parcel;

        if (id < n->parcel->trackingID)
            return searchNode(n->left, id);

        return searchNode(n->right, id);
    }

    void inorderNode(Node* n)
    {
        if (n == NULL)
            return;

        inorderNode(n->left);
        cout << n->parcel->trackingID << " ";
        inorderNode(n->right);
    }

    void destroy(Node* n)
    {
        if (n == NULL)
            return;

        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    ParcelAVL()
    {
        root = NULL;
    }

    ~ParcelAVL()
    {
        destroy(root);
    }

    void insert(Parcel* p)
    {
        root = insertNode(root, p);
    }

    Parcel* search(string id)
    {
        return searchNode(root, id);
    }

    int height()
    {
        return getHeight(root);
    }

    void display()
    {
        if (root == NULL)
            cout << "AVL is empty.";
        else
            inorderNode(root);
        cout << "\n";
    }
};

// Queue for normal deliveries (linked list)

class DeliveryQueue
{
    struct Node
    {
        Parcel* parcel;
        Node* next;

        Node(Parcel* p)
        {
            parcel = p;
            next = NULL;
        }
    };

    Node* frontNode;
    Node* rearNode;

public:
    DeliveryQueue()
    {
        frontNode = NULL;
        rearNode = NULL;
    }

    ~DeliveryQueue()
    {
        while (frontNode != NULL)
        {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }

    bool isEmpty()
    {
        return frontNode == NULL;
    }

    void enqueue(Parcel* p)
    {
        Node* n = new Node(p);

        if (rearNode == NULL)
        {
            frontNode = n;
            rearNode = n;
        }
        else
        {
            rearNode->next = n;
            rearNode = n;
        }
    }

    // Used by undo, so the parcel returns to its old place at the front.
    void enqueueFront(Parcel* p)
    {
        Node* n = new Node(p);
        n->next = frontNode;
        frontNode = n;

        if (rearNode == NULL)
            rearNode = n;
    }

    Parcel* dequeue()
    {
        if (frontNode == NULL)
            return NULL;

        Node* temp = frontNode;
        Parcel* p = temp->parcel;

        frontNode = frontNode->next;
        if (frontNode == NULL)
            rearNode = NULL;

        delete temp;
        return p;
    }

    // Removes a specific parcel from anywhere in the queue (used by undo).
    bool remove(Parcel* p)
    {
        Node* current = frontNode;
        Node* previous = NULL;

        while (current != NULL)
        {
            if (current->parcel == p)
            {
                if (previous == NULL)
                    frontNode = current->next;
                else
                    previous->next = current->next;

                if (rearNode == current)
                    rearNode = previous;

                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    void display()
    {
        if (frontNode == NULL)
        {
            cout << "No normal deliveries pending.\n";
            return;
        }

        Node* n = frontNode;
        while (n != NULL)
        {
            cout << n->parcel->trackingID << " -> ";
            n = n->next;
        }
        cout << "END\n";
    }
};

// ------------------------------------------------------------
// Max heap for urgent deliveries (array based)
// Higher priority comes first. Equal priority: earlier arrival first.
// ------------------------------------------------------------
class UrgentHeap
{
    Parcel** items;
    int count;
    int capacity;

    // returns true if parcel a should be served before parcel b
    bool higher(Parcel* a, Parcel* b)
    {
        if (a->priority != b->priority)
            return a->priority > b->priority;
        return a->arrivalNumber < b->arrivalNumber;
    }

    void swapItems(int a, int b)
    {
        Parcel* temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    void moveUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;

            if (higher(items[i], items[parent]) == false)
                break;

            swapItems(i, parent);
            i = parent;
        }
    }

    void moveDown(int i)
    {
        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;

            if (left < count && higher(items[left], items[best]))
                best = left;

            if (right < count && higher(items[right], items[best]))
                best = right;

            if (best == i)
                break;

            swapItems(i, best);
            i = best;
        }
    }

    void grow()
    {
        int newCapacity = capacity * 2;
        Parcel** newItems = new Parcel * [newCapacity];

        for (int i = 0; i < count; i++)
            newItems[i] = items[i];

        delete[] items;
        items = newItems;
        capacity = newCapacity;
    }

public:
    UrgentHeap()
    {
        count = 0;
        capacity = 8;
        items = new Parcel * [capacity];
    }

    ~UrgentHeap()
    {
        delete[] items;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    void insert(Parcel* p)
    {
        if (count == capacity)
            grow();

        items[count] = p;
        moveUp(count);
        count++;
    }

    Parcel* removeTop()
    {
        if (count == 0)
            return NULL;

        Parcel* top = items[0];
        count--;

        if (count > 0)
        {
            items[0] = items[count];
            moveDown(0);
        }
        return top;
    }

    // Removes a specific parcel (used by undo).
    bool remove(Parcel* p)
    {
        int i = 0;
        while (i < count && items[i] != p)
            i++;

        if (i == count)
            return false;

        count--;

        if (i < count)
        {
            items[i] = items[count];
            moveUp(i);
            moveDown(i);
        }
        return true;
    }

    void display()
    {
        if (count == 0)
        {
            cout << "No urgent deliveries pending.\n";
            return;
        }

        for (int i = 0; i < count; i++)
        {
            cout << items[i]->trackingID << " (priority "
                << items[i]->priority << ")\n";
        }
    }
};


// Delivery history (singly linked list, newest first)

class DeliveryHistory
{
    struct Node
    {
        string trackingID;
        string action;
        Node* next;

        Node(string t, string a)
        {
            trackingID = t;
            action = a;
            next = NULL;
        }
    };

    Node* head;

public:
    DeliveryHistory()
    {
        head = NULL;
    }

    ~DeliveryHistory()
    {
        while (head != NULL)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void add(string id, string action)
    {
        Node* n = new Node(id, action);
        n->next = head;
        head = n;
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "No delivery history yet.\n";
            return;
        }

        cout << "\nDELIVERY HISTORY (newest first)\n";
        Node* n = head;
        while (n != NULL)
        {
            cout << n->trackingID << " - " << n->action << "\n";
            n = n->next;
        }
    }
};


// Undo stack (linked list)
// Operation codes:
//   1 = added to normal queue     2 = added to urgent heap
//   3 = marked as delivered
//   4 = dispatched from queue     5 = dispatched from heap

class UndoStack
{
    struct Node
    {
        Parcel* parcel;
        DeliveryStatus oldStatus;
        int operation;
        Node* next;

        Node(Parcel* p, DeliveryStatus s, int o)
        {
            parcel = p;
            oldStatus = s;
            operation = o;
            next = NULL;
        }
    };

    Node* topNode;

public:
    UndoStack()
    {
        topNode = NULL;
    }

    ~UndoStack()
    {
        while (topNode != NULL)
        {
            Node* temp = topNode;
            topNode = topNode->next;
            delete temp;
        }
    }

    bool isEmpty()
    {
        return topNode == NULL;
    }

    void push(Parcel* p, DeliveryStatus oldStatus, int operation)
    {
        Node* n = new Node(p, oldStatus, operation);
        n->next = topNode;
        topNode = n;
    }

    Parcel* topParcel()
    {
        return topNode->parcel;
    }

    DeliveryStatus topOldStatus()
    {
        return topNode->oldStatus;
    }

    int topOperation()
    {
        return topNode->operation;
    }

    void pop()
    {
        if (topNode == NULL)
            return;

        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
};


// Small queue and stack of integers (used by BFS and DFS)

class IntQueue
{
    struct Node
    {
        int value;
        Node* next;
    };

    Node* frontNode;
    Node* rearNode;

public:
    IntQueue()
    {
        frontNode = NULL;
        rearNode = NULL;
    }

    ~IntQueue()
    {
        while (frontNode != NULL)
            dequeue();
    }

    bool isEmpty()
    {
        return frontNode == NULL;
    }

    void enqueue(int v)
    {
        Node* n = new Node;
        n->value = v;
        n->next = NULL;

        if (rearNode == NULL)
        {
            frontNode = n;
            rearNode = n;
        }
        else
        {
            rearNode->next = n;
            rearNode = n;
        }
    }

    int dequeue()
    {
        Node* temp = frontNode;
        int v = temp->value;

        frontNode = frontNode->next;
        if (frontNode == NULL)
            rearNode = NULL;

        delete temp;
        return v;
    }
};

class IntStack
{
    struct Node
    {
        int value;
        Node* next;
    };

    Node* topNode;

public:
    IntStack()
    {
        topNode = NULL;
    }

    ~IntStack()
    {
        while (topNode != NULL)
            pop();
    }

    bool isEmpty()
    {
        return topNode == NULL;
    }

    void push(int v)
    {
        Node* n = new Node;
        n->value = v;
        n->next = topNode;
        topNode = n;
    }

    int pop()
    {
        Node* temp = topNode;
        int v = temp->value;
        topNode = topNode->next;
        delete temp;
        return v;
    }
};


// City graph: adjacency list AND adjacency matrix

class CityGraph
{
    struct Edge
    {
        int destination;
        int weight;
        Edge* next;

        Edge(int d, int w)
        {
            destination = d;
            weight = w;
            next = NULL;
        }
    };

    string names[MAX_LOCATIONS];
    Edge* heads[MAX_LOCATIONS];
    int matrix[MAX_LOCATIONS][MAX_LOCATIONS];
    int vertices;

    int findLocation(string name)
    {
        for (int i = 0; i < vertices; i++)
        {
            if (names[i] == name)
                return i;
        }
        return -1;
    }

    // Adds an edge from -> to in the adjacency list (updates weight if it exists).
    void addEdge(int from, int to, int weight)
    {
        Edge* e = heads[from];
        while (e != NULL)
        {
            if (e->destination == to)
            {
                e->weight = weight;
                return;
            }
            e = e->next;
        }

        Edge* n = new Edge(to, weight);
        n->next = heads[from];
        heads[from] = n;
    }

public:
    CityGraph()
    {
        vertices = 0;
        for (int i = 0; i < MAX_LOCATIONS; i++)
        {
            heads[i] = NULL;
            for (int j = 0; j < MAX_LOCATIONS; j++)
                matrix[i][j] = 0;
        }
    }

    ~CityGraph()
    {
        for (int i = 0; i < MAX_LOCATIONS; i++)
        {
            while (heads[i] != NULL)
            {
                Edge* temp = heads[i];
                heads[i] = heads[i]->next;
                delete temp;
            }
        }
    }

    int size()
    {
        return vertices;
    }

    bool addLocation(string name)
    {
        if (name == "" || vertices == MAX_LOCATIONS)
            return false;

        if (findLocation(name) != -1)
            return false;

        names[vertices] = name;
        vertices++;
        return true;
    }

    bool addRoad(string a, string b, int weight)
    {
        int x = findLocation(a);
        int y = findLocation(b);

        if (x == -1 || y == -1 || x == y || weight <= 0)
            return false;

        matrix[x][y] = weight;
        matrix[y][x] = weight;

        addEdge(x, y, weight);
        addEdge(y, x, weight);
        return true;
    }

    void display()
    {
        if (vertices == 0)
        {
            cout << "No locations in the network.\n";
            return;
        }

        cout << "\nADJACENCY LIST\n";
        for (int i = 0; i < vertices; i++)
        {
            cout << i << ": " << names[i] << " -> ";

            Edge* e = heads[i];
            while (e != NULL)
            {
                cout << names[e->destination] << "(" << e->weight << ") ";
                e = e->next;
            }
            cout << "\n";
        }

        cout << "\nADJACENCY MATRIX\n    ";
        for (int i = 0; i < vertices; i++)
            cout << setw(4) << i;
        cout << "\n";

        for (int i = 0; i < vertices; i++)
        {
            cout << setw(3) << i << " ";
            for (int j = 0; j < vertices; j++)
                cout << setw(4) << matrix[i][j];
            cout << "\n";
        }
        cout << "(0 means no direct road)\n";
    }

    // Breadth First Search using a queue
    void bfs(string start)
    {
        int s = findLocation(start);
        if (s == -1)
        {
            cout << "Location not found.\n";
            return;
        }

        bool visited[MAX_LOCATIONS];
        for (int i = 0; i < MAX_LOCATIONS; i++)
            visited[i] = false;

        IntQueue q;
        visited[s] = true;
        q.enqueue(s);

        cout << "BFS order: ";
        while (q.isEmpty() == false)
        {
            int u = q.dequeue();
            cout << names[u] << " ";

            Edge* e = heads[u];
            while (e != NULL)
            {
                if (visited[e->destination] == false)
                {
                    visited[e->destination] = true;
                    q.enqueue(e->destination);
                }
                e = e->next;
            }
        }
        cout << "\n";
    }

    // Depth First Search using a stack
    void dfs(string start)
    {
        int s = findLocation(start);
        if (s == -1)
        {
            cout << "Location not found.\n";
            return;
        }

        bool visited[MAX_LOCATIONS];
        for (int i = 0; i < MAX_LOCATIONS; i++)
            visited[i] = false;

        IntStack st;
        st.push(s);

        cout << "DFS order: ";
        while (st.isEmpty() == false)
        {
            int u = st.pop();

            if (visited[u] == true)
                continue;

            visited[u] = true;
            cout << names[u] << " ";

            Edge* e = heads[u];
            while (e != NULL)
            {
                if (visited[e->destination] == false)
                    st.push(e->destination);
                e = e->next;
            }
        }
        cout << "\n";
    }

    // Is destination reachable from source? (uses BFS)
    bool reachable(string from, string to)
    {
        int s = findLocation(from);
        int d = findLocation(to);

        if (s == -1 || d == -1)
            return false;

        bool visited[MAX_LOCATIONS];
        for (int i = 0; i < MAX_LOCATIONS; i++)
            visited[i] = false;

        IntQueue q;
        visited[s] = true;
        q.enqueue(s);

        while (q.isEmpty() == false)
        {
            int u = q.dequeue();

            if (u == d)
                return true;

            Edge* e = heads[u];
            while (e != NULL)
            {
                if (visited[e->destination] == false)
                {
                    visited[e->destination] = true;
                    q.enqueue(e->destination);
                }
                e = e->next;
            }
        }
        return false;
    }

    // Dijkstra's shortest path
    void dijkstra(string from, string to)
    {
        int s = findLocation(from);
        int d = findLocation(to);

        if (s == -1 || d == -1)
        {
            cout << "Invalid source or destination.\n";
            return;
        }

        int dist[MAX_LOCATIONS];
        int previous[MAX_LOCATIONS];
        bool done[MAX_LOCATIONS];

        for (int i = 0; i < vertices; i++)
        {
            dist[i] = INF;
            previous[i] = -1;
            done[i] = false;
        }
        dist[s] = 0;

        for (int step = 0; step < vertices; step++)
        {
            // pick the unfinished location with the smallest distance
            int u = -1;
            int best = INF;
            for (int i = 0; i < vertices; i++)
            {
                if (done[i] == false && dist[i] < best)
                {
                    best = dist[i];
                    u = i;
                }
            }

            if (u == -1)
                break;

            done[u] = true;

            // try to improve the neighbours of u
            Edge* e = heads[u];
            while (e != NULL)
            {
                int v = e->destination;
                if (done[v] == false && dist[u] + e->weight < dist[v])
                {
                    dist[v] = dist[u] + e->weight;
                    previous[v] = u;
                }
                e = e->next;
            }
        }

        if (dist[d] == INF)
        {
            cout << "No route exists between these locations.\n";
            return;
        }

        // build the path backwards, then print it forwards
        int path[MAX_LOCATIONS];
        int n = 0;
        int v = d;
        while (v != -1)
        {
            path[n] = v;
            n++;
            v = previous[v];
        }

        cout << "Recommended route: ";
        for (int i = n - 1; i >= 0; i--)
        {
            cout << names[path[i]];
            if (i > 0)
                cout << " -> ";
        }
        cout << "\nTotal distance/cost: " << dist[d] << "\n";
    }

    // Prim's Minimum Spanning Tree (starts from the first location)
    void primMST()
    {
        if (vertices == 0)
        {
            cout << "No locations available.\n";
            return;
        }

        int key[MAX_LOCATIONS];
        int parent[MAX_LOCATIONS];
        bool inTree[MAX_LOCATIONS];

        for (int i = 0; i < vertices; i++)
        {
            key[i] = INF;
            parent[i] = -1;
            inTree[i] = false;
        }
        key[0] = 0;

        int totalCost = 0;
        int edgeCount = 0;

        cout << "Selected connections:\n";

        for (int step = 0; step < vertices; step++)
        {
            // pick the location outside the tree with the smallest key
            int u = -1;
            int best = INF;
            for (int i = 0; i < vertices; i++)
            {
                if (inTree[i] == false && key[i] < best)
                {
                    best = key[i];
                    u = i;
                }
            }

            if (u == -1)
                break;

            inTree[u] = true;

            if (parent[u] != -1)
            {
                cout << "  " << names[parent[u]] << " - " << names[u]
                    << " : " << key[u] << "\n";
                totalCost = totalCost + key[u];
                edgeCount++;
            }

            // update the keys of the neighbours
            Edge* e = heads[u];
            while (e != NULL)
            {
                int v = e->destination;
                if (inTree[v] == false && e->weight < key[v])
                {
                    key[v] = e->weight;
                    parent[v] = u;
                }
                e = e->next;
            }
        }

        cout << "Total minimum network cost: " << totalCost << "\n";

        if (edgeCount < vertices - 1)
        {
            cout << "Note: the network is not fully connected, so only locations "
                << "reachable from " << names[0] << " are included.\n";
        }
    }
};


// Parcel manager: linked list + hash table + BST + AVL


class ParcelManager
{
    Parcel* head;       // this list owns (and deletes) all parcels
    HashTable hash;
    ParcelBST bst;
    ParcelAVL avl;
    int total;
    int arrivalCounter;

public:
    ParcelManager()
    {
        head = NULL;
        total = 0;
        arrivalCounter = 0;
    }

    ~ParcelManager()
    {
        while (head != NULL)
        {
            Parcel* temp = head;
            head = head->next;
            delete temp;
        }
    }

    Parcel* find(string id)
    {
        return hash.search(id);
    }

    bool add(string id, int customer, string source, string dest,
        float weight, int priority)
    {
        if (find(id) != NULL)
            return false;
        if (total >= HASH_SIZE - 1)
            return false;
        if (weight <= 0)
            return false;
        if (priority < 1 || priority > 10)
            return false;

        Parcel* p = new Parcel(id, customer, source, dest, weight, priority);
        arrivalCounter++;
        p->arrivalNumber = arrivalCounter;

        p->next = head;
        head = p;

        hash.insert(p);
        bst.insert(p);
        avl.insert(p);
        total++;
        return true;
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "No parcels registered.\n";
            return;
        }

        cout << "\nPARCEL RECORDS\n";
        Parcel* p = head;
        while (p != NULL)
        {
            cout << p->trackingID << " | Customer " << p->customerID << " | "
                << p->source << " -> " << p->destination << " | "
                << p->weight << " kg | Priority " << p->priority << " | "
                << statusName(p->status) << "\n";
            p = p->next;
        }
    }

    int count()
    {
        return total;
    }

    void showTreeComparison()
    {
        cout << "Parcels in index: " << total << "\n";
        cout << "BST height: " << bst.height() << "\n";
        cout << "AVL height: " << avl.height() << "\n";

        cout << "\nBST inorder: ";
        bst.display();
        cout << "AVL inorder: ";
        avl.display();
    }
};

// ------------------------------------------------------------
// Main system (menu and all features)
// ------------------------------------------------------------
class RouteWiseSystem
{
    CustomerManager customers;
    ParcelManager parcels;
    DeliveryQueue normalQueue;
    UrgentHeap urgentHeap;
    DeliveryHistory history;
    UndoStack undoStack;
    CityGraph graph;
    int normalCount;
    int urgentCount;
    int processedCount;

    void recordChange(Parcel* p, DeliveryStatus oldStatus, int operation, string action)
    {
        undoStack.push(p, oldStatus, operation);
        history.add(p->trackingID, action);
    }

    void registerCustomer()
    {
        int id;
        string name, phone, address;

        cout << "Customer ID: ";
        cin >> id;
        cin.ignore(1000, '\n');

        cout << "Name: ";
        getline(cin, name);
        cout << "Phone: ";
        getline(cin, phone);
        cout << "Address: ";
        getline(cin, address);

        if (customers.add(id, name, phone, address))
            cout << "Customer registered successfully.\n";
        else
            cout << "Could not register: ID already exists.\n";
    }

    void registerParcel()
    {
        string id, source, dest;
        int customerID, priority;
        float weight;

        cout << "Tracking ID: ";
        cin >> id;
        cout << "Customer ID: ";
        cin >> customerID;

        if (customers.find(customerID) == NULL)
        {
            cout << "Customer does not exist. Register the customer first.\n";
            return;
        }

        cin.ignore(1000, '\n');
        cout << "Source: ";
        getline(cin, source);
        cout << "Destination: ";
        getline(cin, dest);
        cout << "Weight (kg): ";
        cin >> weight;
        cout << "Priority (1-10): ";
        cin >> priority;

        if (parcels.add(id, customerID, source, dest, weight, priority))
            cout << "Parcel registered successfully.\n";
        else
            cout << "Could not register parcel (duplicate ID, bad weight or bad priority).\n";
    }

    void searchParcel()
    {
        string id;
        cout << "Enter tracking ID: ";
        cin >> id;

        Parcel* p = parcels.find(id);    // fast lookup using the hash table
        if (p == NULL)
        {
            cout << "Parcel not found.\n";
            return;
        }

        cout << "Tracking ID: " << p->trackingID << "\n";
        cout << "Customer ID: " << p->customerID << "\n";
        cout << "Route: " << p->source << " -> " << p->destination << "\n";
        cout << "Weight: " << p->weight << " kg\n";
        cout << "Priority: " << p->priority << "\n";
        cout << "Status: " << statusName(p->status) << "\n";
    }

    void addNormal()
    {
        string id;
        cout << "Tracking ID: ";
        cin >> id;

        Parcel* p = parcels.find(id);
        if (p == NULL)
        {
            cout << "Parcel not found.\n";
            return;
        }
        if (p->status != REGISTERED)
        {
            cout << "Parcel is already in the delivery workflow.\n";
            return;
        }

        DeliveryStatus oldStatus = p->status;
        p->status = PENDING;
        normalQueue.enqueue(p);
        normalCount++;

        recordChange(p, oldStatus, 1, "Added to normal delivery queue");
        cout << "Normal delivery request added.\n";
    }

    void addUrgent()
    {
        string id;
        cout << "Tracking ID: ";
        cin >> id;

        Parcel* p = parcels.find(id);
        if (p == NULL)
        {
            cout << "Parcel not found.\n";
            return;
        }
        if (p->status != REGISTERED)
        {
            cout << "Parcel is already in the delivery workflow.\n";
            return;
        }

        DeliveryStatus oldStatus = p->status;
        p->status = PENDING;
        urgentHeap.insert(p);
        urgentCount++;

        recordChange(p, oldStatus, 2, "Added to urgent delivery heap");
        cout << "Urgent delivery request added.\n";
    }

    void processNext()
    {
        Parcel* p = NULL;
        int operation = 0;

        // urgent parcels are always served before normal ones
        if (urgentHeap.isEmpty() == false)
        {
            p = urgentHeap.removeTop();
            operation = 5;
            urgentCount--;
        }
        else if (normalQueue.isEmpty() == false)
        {
            p = normalQueue.dequeue();
            operation = 4;
            normalCount--;
        }

        if (p == NULL)
        {
            cout << "No pending deliveries.\n";
            return;
        }

        DeliveryStatus oldStatus = p->status;
        p->status = IN_TRANSIT;
        processedCount++;

        recordChange(p, oldStatus, operation, "Dispatched for delivery");
        cout << "Dispatched parcel " << p->trackingID
            << " (priority " << p->priority << ").\n";
    }

    void markDelivered()
    {
        string id;
        cout << "Tracking ID to mark delivered: ";
        cin >> id;

        Parcel* p = parcels.find(id);
        if (p == NULL)
        {
            cout << "Parcel not found.\n";
            return;
        }
        if (p->status != IN_TRANSIT)
        {
            cout << "Parcel must be in transit before it can be delivered.\n";
            return;
        }

        DeliveryStatus oldStatus = p->status;
        p->status = DELIVERED;

        recordChange(p, oldStatus, 3, "Marked as delivered");
        cout << "Parcel marked as delivered.\n";
    }

    void undo()
    {
        if (undoStack.isEmpty())
        {
            cout << "Nothing to undo.\n";
            return;
        }

        Parcel* p = undoStack.topParcel();
        DeliveryStatus oldStatus = undoStack.topOldStatus();
        int operation = undoStack.topOperation();
        undoStack.pop();

        if (operation == 1)
        {
            normalQueue.remove(p);
            normalCount--;
        }
        else if (operation == 2)
        {
            urgentHeap.remove(p);
            urgentCount--;
        }
        else if (operation == 4)
        {
            normalQueue.enqueueFront(p);
            normalCount++;
            processedCount--;
        }
        else if (operation == 5)
        {
            urgentHeap.insert(p);
            urgentCount++;
            processedCount--;
        }
        // operation 3 (delivered) only needs the status to be restored

        p->status = oldStatus;
        history.add(p->trackingID, "Last operation undone");

        cout << "Undo done for parcel " << p->trackingID
            << ". Current status: " << statusName(p->status) << "\n";
    }

    void showPending()
    {
        cout << "\nNORMAL QUEUE (first come, first served)\n";
        normalQueue.display();

        cout << "\nURGENT HEAP (highest priority first)\n";
        urgentHeap.display();
    }

    void addLocation()
    {
        string name;
        cin.ignore(1000, '\n');
        cout << "New location name: ";
        getline(cin, name);

        if (graph.addLocation(name))
            cout << "Location added.\n";
        else
            cout << "Could not add location (empty, duplicate or maximum reached).\n";
    }

    void addRoad()
    {
        string a, b;
        int weight;

        cin.ignore(1000, '\n');
        cout << "First location: ";
        getline(cin, a);
        cout << "Second location: ";
        getline(cin, b);
        cout << "Distance/cost: ";
        cin >> weight;

        if (graph.addRoad(a, b, weight))
            cout << "Road added.\n";
        else
            cout << "Could not add road. Check the names and the weight.\n";
    }

    void traverse(bool useBFS)
    {
        string start, dest;

        cin.ignore(1000, '\n');
        cout << "Starting location: ";
        getline(cin, start);

        if (useBFS)
            graph.bfs(start);
        else
            graph.dfs(start);

        cout << "Destination to check (or - to skip): ";
        getline(cin, dest);

        if (dest != "-")
        {
            if (graph.reachable(start, dest))
                cout << "Destination is reachable.\n";
            else
                cout << "Destination is NOT reachable.\n";
        }
    }

    void shortestRoute()
    {
        string a, b;

        cin.ignore(1000, '\n');
        cout << "Source location: ";
        getline(cin, a);
        cout << "Destination location: ";
        getline(cin, b);

        graph.dijkstra(a, b);
    }

    void showStatistics()
    {
        cout << "Customers: " << customers.count() << "\n";
        cout << "Parcels: " << parcels.count() << "\n";
        cout << "Locations: " << graph.size() << "\n";
        cout << "Normal deliveries pending: " << normalCount << "\n";
        cout << "Urgent deliveries pending: " << urgentCount << "\n";
        cout << "Dispatched so far: " << processedCount << "\n";
    }

    void showMenu()
    {
        cout << "\n====================================================\n";
        cout << "             ROUTEWISE DELIVERY SYSTEM\n";
        cout << "====================================================\n";
        cout << " 1. Register Customer\n";
        cout << " 2. Register Parcel\n";
        cout << " 3. Search Parcel\n";
        cout << " 4. Add Normal Delivery Request\n";
        cout << " 5. Add Urgent Delivery Request\n";
        cout << " 6. Process Next Delivery\n";
        cout << " 7. Mark Parcel as Delivered\n";
        cout << " 8. Undo Last Operation\n";
        cout << " 9. Display Pending Deliveries\n";
        cout << "10. Display Parcel Records\n";
        cout << "11. Display Customers\n";
        cout << "12. Display Delivery History\n";
        cout << "13. Display City Network\n";
        cout << "14. Add Delivery Location\n";
        cout << "15. Add Road\n";
        cout << "16. BFS Network Traversal\n";
        cout << "17. DFS Network Traversal\n";
        cout << "18. Find Shortest Delivery Route\n";
        cout << "19. Generate Minimum Delivery Network\n";
        cout << "20. Compare BST and AVL Performance\n";
        cout << "21. Display System Statistics\n";
        cout << " 0. Exit\n";
        cout << "====================================================\n";
        cout << "Choice: ";
    }

public:
    RouteWiseSystem()
    {
        normalCount = 0;
        urgentCount = 0;
        processedCount = 0;
    }

    void run()
    {
        int choice = -1;

        while (choice != 0)
        {
            showMenu();
            cin >> choice;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Please enter a number.\n";
                choice = -1;
                continue;
            }

            switch (choice)
            {
            case 1:  registerCustomer();       break;
            case 2:  registerParcel();         break;
            case 3:  searchParcel();           break;
            case 4:  addNormal();              break;
            case 5:  addUrgent();              break;
            case 6:  processNext();            break;
            case 7:  markDelivered();          break;
            case 8:  undo();                   break;
            case 9:  showPending();            break;
            case 10: parcels.display();        break;
            case 11: customers.display();      break;
            case 12: history.display();        break;
            case 13: graph.display();          break;
            case 14: addLocation();            break;
            case 15: addRoad();                break;
            case 16: traverse(true);           break;
            case 17: traverse(false);          break;
            case 18: shortestRoute();          break;
            case 19: graph.primMST();          break;
            case 20: parcels.showTreeComparison(); break;
            case 21: showStatistics();         break;
            case 0:  cout << "Thank you for using RouteWise.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
            }
        }
    }
};

int main()
{
    RouteWiseSystem system;
    system.run();
    return 0;
}
