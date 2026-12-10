#include <iostream>
#include <string>
using namespace std;

class Word {
    public:
    char symbol;
    string code;
    Word* left;
    Word* right;

    Word(char s, string c) {
        symbol = s;
        code = c;
        left = right = NULL;
    }
};

class BST{
public:
 Word* rootBySymbol = NULL;
 Word* rootByCode = NULL;

Word* insertSymbol(Word* root, char s, string c) {
    if (root == NULL) return new Word(s, c);
    if (s < root->symbol)
        root->left = insertSymbol(root->left, s, c);
    else if (s > root->symbol)
        root->right = insertSymbol(root->right, s, c);
    else {
        cout << "Symbol already exists, duplication not allowed\n";
    }
    return root;
}

Word* insertCode(Word* root, char s, string c) {
    if (root == NULL) return new Word(s, c);
    if (c < root->code)
        root->left = insertCode(root->left, s, c);
    else if (c > root->code)
        root->right = insertCode(root->right, s, c);
    else {
        cout << "Code already exists, duplication not allowed\n";
    }
    return root;
}

string searchBySymbol(Word* root, char s) {
    if (root == NULL) 
     return "NOT_FOUND";

    if (s == root->symbol) 
     return root->code;

    if (s < root->symbol) 
     return searchBySymbol(root->left, s);
    
    return searchBySymbol(root->right, s);
}

char searchByCode(Word* root, string c) {
    if (root == NULL) return '?';
    if (c == root->code) return root->symbol;
    if (c < root->code) return searchByCode(root->left, c);
    return searchByCode(root->right, c);
}

void display(Word* root) {   //inorder
    if (root == NULL) 
    return;

    display(root->left);
    cout << root->symbol << " -> " << root->code << endl;
    display(root->right);
}

Word* findMin(Word* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

Word* deleteSymbol(Word* root, char s) {
    if (root == NULL) 
    return root;

    if (s < root->symbol) root->left = deleteSymbol(root->left, s);
    else if (s > root->symbol) root->right = deleteSymbol(root->right, s);
    else {
        if (root->left == NULL && root->right == NULL) {
            delete root; return NULL;
        }
        
        else if (root->left == NULL) {
            Word* temp = root->right; 
            delete root; 
            return temp;
        }
        else if (root->right == NULL) {
            Word* temp = root->left; 
            delete root; 
            return temp;
        }
        
        Word* temp = findMin(root->right);
        root->symbol = temp->symbol;
        root->code = temp->code;
        root->right = deleteSymbol(root->right, temp->symbol);
    }
    return root;
 }
};

int main() {
    BST bst;
    int choice;
    char sym;
    string cd, msg;

    bst.rootBySymbol = bst.insertSymbol(bst.rootBySymbol, 'A', "1");
    bst.rootByCode = bst.insertCode(bst.rootByCode, 'A', "1");
    bst.rootBySymbol = bst.insertSymbol(bst.rootBySymbol, 'B', "01");
    bst.rootByCode = bst.insertCode(bst.rootByCode, 'B', "01");
    bst.rootBySymbol = bst.insertSymbol(bst.rootBySymbol, 'C', "001");
    bst.rootByCode = bst.insertCode(bst.rootByCode, 'C', "001");

    do {
        cout << "\n~~~ E4 Symbol Dictionary ~~~\n";
        cout << "1. Add Symbol\n2. Encode Message\n3. Decode Code\n4. Display Dictionary\n5. Delete Symbol\n6. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Symbol (A-Z): "; cin >> sym;
            cout << "Enter Code (0/1): "; cin >> cd;
            bst.rootBySymbol = bst.insertSymbol(bst.rootBySymbol, sym, cd);
            bst.rootByCode = bst.insertCode(bst.rootByCode, sym, cd);
            cout << "Added successfully!\n";
        }
        else if (choice == 2) {
            cout << "Enter Message : "; cin >> msg;
            cout << "Encoded: ";
            for (int i = 0; i < (int)msg.length(); i++) {
                string res = bst.searchBySymbol(bst.rootBySymbol, msg[i]);
                if (res == "NOT_FOUND") cout << "? ";
                else cout << res << " ";
            }
            cout << endl;
        }
        else if (choice == 3) {
            cout << "How many codes you want to decode? ";
            int n; 
            cin >> n;
            cout << "Enter codes one by one:\n";
            cout << "Decoded: ";
            for (int i = 0; i < n; i++) {
                cin >> cd;
                cout << bst.searchByCode(bst.rootByCode, cd);
            }
            cout << endl;
        }
        else if (choice == 4) {
            cout << "Dictionary:\n";
            bst.display(bst.rootBySymbol);
        }
        else if (choice == 5) {
            cout << "Enter the symbol you want to delete "; cin >> sym;
            bst.rootBySymbol = bst.deleteSymbol(bst.rootBySymbol, sym);
            cout << "Deleted successfully!\n";
        }
    } while (choice != 6);

    return 0;
}