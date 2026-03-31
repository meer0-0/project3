#include <iostream>
using namespace std;

// Node structure
struct Node {
    string signature;
    int severity;
    Node* left;
    Node* right;

    Node(string sig, int sev) {
        signature = sig;
        severity = sev;
        left = right = NULL;
    }
};

// BST Class
class MalwareBST {
private:
    Node* root;

    // Insert function
    Node* insert(Node* root, string sig, int sev) {
        if (root == NULL) {
            return new Node(sig, sev);
        }

        if (sig < root->signature) {
            root->left = insert(root->left, sig, sev);
        }
        else if (sig > root->signature) {
            root->right = insert(root->right, sig, sev);
        }
        else {
            cout << "?? Signature already exists!\n";
        }

        return root;
    }

    // Search function
    Node* search(Node* root, string sig) {
        if (root == NULL || root->signature == sig)
            return root;

        if (sig < root->signature)
            return search(root->left, sig);

        return search(root->right, sig);
    }

    // Inorder traversal
    void inorder(Node* root) {
        if (root == NULL) return;

        inorder(root->left);
        cout << "Signature: " << root->signature
             << " | Severity: " << root->severity << endl;
        inorder(root->right);
    }

    // Show high severity threats
    void highSeverity(Node* root, int threshold) {
        if (root == NULL) return;

        highSeverity(root->left, threshold);

        if (root->severity >= threshold) {
            cout << "?? HIGH RISK ? " << root->signature
                 << " (Severity: " << root->severity << ")\n";
        }

        highSeverity(root->right, threshold);
    }

public:
    MalwareBST() {
        root = NULL;
    }

    void insertSignature(string sig, int sev) {
        root = insert(root, sig, sev);
    }

    void searchSignature(string sig) {
        Node* result = search(root, sig);

        if (result != NULL) {
            cout << "? Found: " << result->signature
                 << " | Severity: " << result->severity << endl;
        } else {
            cout << "? Signature not found!\n";
        }
    }

    void displayAll() {
        cout << "\n?? Malware Signatures:\n";
        inorder(root);
    }

    void showHighSeverity(int threshold) {
        cout << "\n?? High Severity Threats:\n";
        highSeverity(root, threshold);
    }
};

// Main function
int main() {
    MalwareBST scanner;
    int choice;
    string sig;
    int sev;

    while (true) {
        cout << "\n--- Malware Signature Scanner ---\n";
        cout << "1. Add Signature\n";
        cout << "2. Search Signature\n";
        cout << "3. Display All\n";
        cout << "4. Show High Severity\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter signature: ";
            cin >> sig;
            cout << "Enter severity (1-10): ";
            cin >> sev;
            scanner.insertSignature(sig, sev);
            break;

        case 2:
            cout << "Enter signature to search: ";
            cin >> sig;
            scanner.searchSignature(sig);
            break;

        case 3:
            scanner.displayAll();
            break;

        case 4:
            cout << "Enter severity threshold: ";
            cin >> sev;
            scanner.showHighSeverity(sev);
            break;

        case 5:
            return 0;

        default:
            cout << "Invalid choice!\n";
        }
    }
}