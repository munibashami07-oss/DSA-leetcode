
#include <iostream>
using namespace std;

class AVLTree
{
private:

    struct Node
    {
        int key;
        int height;
        Node* left;
        Node* right;

        Node(int value)
        {
            key = value;
            height = 0;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root = nullptr;

    // Calculate height
    static int height(Node* node)
    {
        if (node == nullptr)
            return -1;

        return node->height;
    }

    // Update height without using max()
    static void updateHeight(Node* node)
    {
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        if (leftHeight > rightHeight)
            node->height = 1 + leftHeight;
        else
            node->height = 1 + rightHeight;
    }

    // Calculate balance factor
    static int balance(Node* node)
    {
        if (node == nullptr)
            return 0;

        return height(node->left) - height(node->right);
    }

    // Right Rotation (LL)
    static Node* rotateRight(Node* z)
    {
        Node* y = z->left;
        Node* middle = y->right;

        z->left = middle;
        y->right = z;

        updateHeight(z);
        updateHeight(y);

        return y;
    }

    // Left Rotation (RR)
    static Node* rotateLeft(Node* z)
    {
        Node* y = z->right;
        Node* middle = y->left;

        z->right = middle;
        y->left = z;

        updateHeight(z);
        updateHeight(y);

        return y;
    }

    // Rebalance tree
    static Node* rebalance(Node* node)
    {
        if (node == nullptr)
            return nullptr;

        updateHeight(node);

        int bf = balance(node);

        // Left heavy
        if (bf > 1)
        {
            // LR case
            if (balance(node->left) < 0)
                node->left = rotateLeft(node->left);

            // LL case
            return rotateRight(node);
        }

        // Right heavy
        if (bf < -1)
        {
            // RL case
            if (balance(node->right) > 0)
                node->right = rotateRight(node->right);

            // RR case
            return rotateLeft(node);
        }

        return node;
    }

    // Recursive insertion
    static Node* insertRec(Node* node, int key)
    {
        if (node == nullptr)
            return new Node(key);

        if (key < node->key)
            node->left = insertRec(node->left, key);

        else if (key > node->key)
            node->right = insertRec(node->right, key);

        else
            return node;

        return rebalance(node);
    }

    // Search
    static bool searchRec(Node* node, int key)
    {
        if (node == nullptr)
            return false;

        if (key == node->key)
            return true;

        if (key < node->key)
            return searchRec(node->left, key);

        return searchRec(node->right, key);
    }

    // Inorder traversal
    static void inorder(Node* node)
    {
        if (node == nullptr)
            return;

        inorder(node->left);

        cout << node->key << " ";

        inorder(node->right);
    }

    // Preorder traversal
    static void preorder(Node* node)
    {
        if (node == nullptr)
            return;

        cout << node->key
             << "(h=" << node->height
             << ", BF=" << balance(node) << ") ";

        preorder(node->left);
        preorder(node->right);
    }

    // Delete all nodes from memory
    static void destroy(Node* node)
    {
        if (node == nullptr)
            return;

        destroy(node->left);
        destroy(node->right);

        delete node;
    }

    // Recursive deletion
    static Node* removeRec(Node* node, int key)
    {
        if (node == nullptr)
            return nullptr;

        if (key < node->key)
        {
            node->left = removeRec(node->left, key);
        }

        else if (key > node->key)
        {
            node->right = removeRec(node->right, key);
        }

        else
        {
            // Node has zero or one child
            if (node->left == nullptr ||
                node->right == nullptr)
            {
                Node* child;

                if (node->left != nullptr)
                    child = node->left;
                else
                    child = node->right;

                delete node;

                return child;
            }

            // Node has two children
            // Find inorder successor

            Node* successor = node->right;

            while (successor->left != nullptr)
            {
                successor = successor->left;
            }

            node->key = successor->key;

            node->right =
                removeRec(node->right, successor->key);
        }

        return rebalance(node);
    }

public:

    AVLTree()
    {
        root = nullptr;
    }

    ~AVLTree()
    {
        destroy(root);
    }

    AVLTree(const AVLTree&) = delete;

    AVLTree& operator=(const AVLTree&) = delete;

    // Public insertion
    void insert(int key)
    {
        root = insertRec(root, key);
    }

    // Public search
    bool search(int key)
    {
        return searchRec(root, key);
    }

    // Public deletion
    void remove(int key)
    {
        root = removeRec(root, key);
    }

    // Display tree
    void display()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "Root: " << root->key << endl;

        cout << "Inorder: ";
        inorder(root);

        cout << "\nPreorder (height and BF): ";
        preorder(root);

        cout << endl;
    }
};


// Run insertion cases
void runCase(const char* name, int keys[], int count)
{
    AVLTree tree;

    for (int i = 0; i < count; i++)
    {
        tree.insert(keys[i]);
    }

    cout << "\nCase " << name << endl;

    tree.display();
}


// Run deletion tests
void runDeletionTest(
    const char* name,
    int keys[],
    int count,
    int removeKey)
{
    AVLTree tree;

    for (int i = 0; i < count; i++)
    {
        tree.insert(keys[i]);
    }

    cout << "\n" << name << endl;

    cout << "Before deletion:\n";
    tree.display();

    tree.remove(removeKey);

    cout << "After deleting " << removeKey << ":\n";
    tree.display();

    cout << "Search " << removeKey << ": "
         << boolalpha << tree.search(removeKey) << endl;
}


// MAIN FUNCTION
int main()
{
    cout << "========== INSERTION CASES ==========\n";

    int a[] = {30, 20, 10};
    int b[] = {10, 20, 30};
    int c[] = {30, 10, 20};
    int d[] = {10, 30, 20};

    runCase("A (LL)", a, 3);
    runCase("B (RR)", b, 3);
    runCase("C (LR)", c, 3);
    runCase("D (RL)", d, 3);


    // Case E
    cout << "\nCase E\n";

    AVLTree tree;

    tree.display();

    int e[] = {30, 20, 40, 15, 25, 10};

    for (int i = 0; i < 6; i++)
    {
        tree.insert(e[i]);
    }

    tree.display();

    cout << "\nInserting duplicate 25:\n";

    tree.insert(25);

    tree.display();

    cout << "Search 25: " << tree.search(25) << endl;
    cout << "Search 99: " << tree.search(99) << endl;


    // INDEPENDENT DELETION TESTS

    cout << "\n========== DELETION TESTS ==========\n";

    // Test 1: Leaf deletion
    int t1[] = {30, 20, 40, 10, 25};

    runDeletionTest("TEST 1", t1, 5, 40);


    // Test 2: One-child deletion
    int t2[] = {40, 20, 60, 50};

    runDeletionTest("TEST 2", t2, 4, 60);


    // Test 3: Two-child deletion
    int t3[] = {40, 20, 60, 10, 30, 50, 70, 80};

    runDeletionTest("TEST 3", t3, 8, 40);


    // Test 4: Missing key
    int t4[] = {20, 10, 30};

    runDeletionTest("TEST 4", t4, 3, 99);


    // Test 5: Empty tree
    cout << "\nTEST 5 (EMPTY TREE)\n";

    AVLTree emptyTree;

    emptyTree.remove(20);

    emptyTree.display();

    cout << "Search 20: "
         << emptyTree.search(20) << endl;


    return 0;
}
