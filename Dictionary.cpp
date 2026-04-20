//-----------------------------------------------------------------------------
// Hans Chalmers
// hchalmer
// 2026 Winter CSE101 PA8
// Dictionary.cpp
// Implementaiton of Dictionary ADT using Red-Black Tree
//-----------------------------------------------------------------------------

#include<iostream>
#include<string>
#include"Dictionary.h"

// Helper Functions (Optional) ---------------------------------------------

// inOrderString()
// Appends a string representation of the tree rooted at R to string s. The
// string appended consists of: "key : value \n" for each key-value pair in
// tree R, arranged in order by keys.
void Dictionary::inOrderString(std::string& s, Node* R) const{
    if (R == nil) return;

    inOrderString(s, R->left);
    s += R->key + " : " + std::to_string(R->val) + "\n";
    inOrderString(s, R->right);
}

// preOrderString()
// Appends a string representation of the tree rooted at R to s. The appended
// string consists of keys only, separated by "\n", with the order determined
// by a pre-order tree walk.
void Dictionary::preOrderString(std::string& s, Node* R) const{
    if (R == nil) return;

    s += R->key + "\n";
    preOrderString(s, R->left);
    preOrderString(s, R->right);
}

// preOrderCopy()
// Recursively inserts a deep copy of the subtree rooted at R into this 
// Dictionary. Recursion terminates at N.
void Dictionary::preOrderCopy(Node* R, Node* N){
    if (R == N) return; 
    setValue(R->key, R->val);

    preOrderCopy(R->left, N);
    preOrderCopy(R->right, N);

}

// postOrderDelete()
// Deletes all Nodes in the subtree rooted at R.
void Dictionary::postOrderDelete(Node* R){
    if (R == nil) return;
    
    postOrderDelete(R->left);
    postOrderDelete(R->right);
    delete R; 

}

// search()
// Searches the subtree rooted at R for a Node with key==k. Returns
// the address of the Node if it exists, returns nil otherwise.
Dictionary::Node* Dictionary::search(Node* R, keyType k) const{ 
    if (R == nil || R->key == k) return R; 

    if (k < R->key){
        return search(R->left, k);
    }
    else {
        return search(R->right, k);
    }
}

// findMin()
// If the subtree rooted at R is not empty, returns a pointer to the 
// leftmost Node in that subtree, otherwise returns nil.
Dictionary::Node* Dictionary::findMin(Node* R){
    if (R == nil) return nil;

    while (R->left != nil){
        R = R->left;
    }
    return R; 
}

// findMax()
// If the subtree rooted at R is not empty, returns a pointer to the 
// rightmost Node in that subtree, otherwise returns nil.
Dictionary::Node* Dictionary::findMax(Node* R){
    if (R == nil) return nil;

    while (R->right != nil){
        R = R->right;
    }
    return R; 
}

// findNext()
// If N does not point to the rightmost Node, returns a pointer to the
// Node after N in an in-order tree walk.  If N points to the rightmost 
// Node, or is nil, returns nil. 
Dictionary::Node* Dictionary::findNext(Node* N){
    if (N == nil) return nil;
    
    if (N->right != nil){ // right subtree exists
        return findMin(N->right); 
    }

    Node* y = N->parent; // move up tree until you moved up from a left child 
    while (y != nil && N == y->right){
        N = y;
        y = y->parent;
    }

    return y;
}

// findPrev()
// If N does not point to the leftmost Node, returns a pointer to the
// Node before N in an in-order tree walk.  If N points to the leftmost 
// Node, or is nil, returns nil.
Dictionary::Node* Dictionary::findPrev(Node* N){
    if (N == nil) return nil;
    
    if (N->left != nil){ // right subtree exists
        return findMax(N->left); 
    }

    Node* y = N->parent; // move up tree until you moved up from a left child 
    while (y != nil && N == y->left){
        N = y;
        y = y->parent;
    }

    return y;
}

// tranplant()
// helper function for delete
// void Dictionary::transplant(Node* x, Node* y){
//     if (x->parent == nil) root = y;
//     else if (x == x->parent->left){
//         x->parent->left = y;
//     }
//     else {
//         x->parent->right = y;
//     }

//     y->parent = x->parent; 
// }

// RBT Helper Functions (Optional) -----------------------------------------
   
    // LeftRotate()
    void Dictionary::LeftRotate(Node* N){
    Node* y = N->right;

    // turn y's left subtree into N's right subtree
    N->right = y->left; 
    if (y->left != nil){
        y->left->parent = N;
    }

    // link y's parent to N
    y->parent = N->parent;
    if (N->parent == nil){
        root = y;
    }
    else if (N == N->parent->left){
        N->parent->left = y;
    }
    else {
        N->parent->right = y;
    }

    // put N on y's left 
    y->left = N;
    N->parent = y; 
    }

    // RightRotate()
    void Dictionary::RightRotate(Node* N){
    Node* y = N->left;

    // turn y's right subtree into N's left subtree
    N->left = y->right; 
    if (y->right != nil){
        y->right->parent = N;
    }

    // link y's parent to N
    y->parent = N->parent;
    if (N->parent == nil){
        root = y;
    }
    else if (N == N->parent->right){
        N->parent->right = y;
    }
    else {
        N->parent->left = y;
    }

    // put N on y's right 
    y->right = N;
    N->parent = y; 
    }

    // RB_InsertFixUP()
    void Dictionary::RB_InsertFixUp(Node* N){
         
        while (N->parent->color == RED){ // while parent is red
            if (N->parent == N->parent->parent->left){
                Node* y = N->parent->parent->right; // uncle
                if (y->color == RED){ // case 1
                    N->parent->color = BLACK;
                    y->color = BLACK;
                    N->parent->parent->color = RED;
                    N = N->parent->parent;
                }
                else{
                    if (N == N->parent->right){ // case 2
                        N = N->parent;
                        LeftRotate(N);
                    }
                    N->parent->color = BLACK; // case 3
                    N->parent->parent->color = RED;
                    RightRotate(N->parent->parent);
                }
            }
            else {
                Node* y = N->parent->parent->left; // aunt
                if (y->color == RED){
                    N->parent->color = BLACK;
                    y ->color = BLACK;
                    N->parent->parent->color = RED; 
                    N = N->parent->parent; 
                }
                else{
                    if (N == N->parent->left){
                    N = N->parent;
                    RightRotate(N);
                    }
                    N->parent->color = BLACK; 
                    N->parent->parent->color = RED;
                    LeftRotate(N->parent->parent);
                }
            }
        }
        root->color = BLACK; 
    }

    // RB_Transplant()
    void Dictionary::RB_Transplant(Node* u, Node* v){
        if (u->parent == nil){
            root = v;
        }
        else if (u == u->parent->left){
            u->parent->left = v;
        }
        else{
            u->parent->right = v;
        }
        
        v->parent = u->parent;
        
        
    }

    // RB_DeleteFixUp()
    void Dictionary::RB_DeleteFixUp(Node* N){
        while (N != root && N->color ==  BLACK){
    
            if (N == N->parent->left){
                Node* w = N->parent->right; // siblinng

                if (w->color == RED){
                    w->color = BLACK;
                    N->parent->color = RED;
                    LeftRotate(N->parent);
                    w = N->parent->right;
                }

                if (w->left->color == BLACK && w->right->color == BLACK){
                    w->color = RED; 
                    N = N->parent;
                }
                else{
                    if (w->right->color == BLACK){
                        w->left->color = BLACK;
                        w->color = RED;
                        RightRotate(w);
                        w = N->parent->right;
                    }
                    w->color = N->parent->color;
                    N->parent->color = BLACK;
                    w->right->color = BLACK;
                    LeftRotate(N->parent);
                    N = root;
                }
            }
            else{
                Node* w = N->parent->left; 

                if (w->color == RED){
                    w->color = BLACK;
                    N->parent->color = RED;
                    RightRotate(N->parent);
                    w = N->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK){
                    w->color = RED;
                    N = N->parent;
                }
                else{
                    if (w->left->color == BLACK){
                        w->right->color = BLACK;
                        w->color = RED;
                        LeftRotate(w);
                        w = N->parent->left;
                    }

                    w->color = N->parent->color;
                    N->parent->color = BLACK;
                    w->left->color = BLACK;
                    RightRotate(N->parent);
                    N = root;
                }
            }
        }
        N->color = BLACK; 
        

    }

    // RB_Delete()
    void Dictionary::RB_Delete(Node* N){
        Node* y = N;
        Node* x;
        int originalcolor = y->color; 
        if (N->left == nil){ // no left child
            x = N->right;
            RB_Transplant(N, N->right); 
        } 
        else if (N->right == nil){ // no right child 
            x = N->left;
            RB_Transplant(N, N->left); 
        } 

        else {                                          // two children
            y = findMin(N->right);
            originalcolor = y->color;
            x = y->right;
            // if (x == nil){ 
            //     x->parent = y->parent; 
            // }

            if (y->parent == N){
                x->parent = y;
            }
            else{
                RB_Transplant(y, y->right);
                y->right = N->right;
                y->right->parent = y;
            }

            RB_Transplant(N, y);
            y->left =  N->left;
            y->left->parent = y;
            y->color = N->color; 
        }

        delete N;
        num_pairs--; 

        if (originalcolor == BLACK){
            RB_DeleteFixUp(x);
        }
    }

// Class Constructors & Destructors ----------------------------------------

// Node constructor
Dictionary::Node::Node(keyType k, valType v){
    key = k;
    val = v;
    parent = nullptr;
    left = nullptr;
    right = nullptr;
    color = RED; 
}

// Creates new Dictionary in the empty state. 
Dictionary::Dictionary(){
    nil = new Node("", -999);
    nil->color = BLACK; 
    nil->parent = nil;
    nil->right = nil;
    nil->left = nil;

    root = nil;
    current = nil;
    num_pairs = 0; 
}

// Copy constructor.
Dictionary::Dictionary(const Dictionary& D){
    nil = new Node("", -999);
    nil->color = BLACK; 
    nil->parent = nil;
    nil->right = nil;
    nil->left = nil;

    root = nil;
    current = nil;
    num_pairs = 0;

    preOrderCopy(D.root, D.nil);
}

// Destructor
Dictionary::~Dictionary(){
    clear();
    delete nil;
}


// Access functions --------------------------------------------------------

// size()
// Returns the size of this Dictionary.
int Dictionary::size() const{
    return num_pairs;
}

// contains()
// Returns true if there exists a pair such that key==k, and returns false
// otherwise.
bool Dictionary::contains(keyType k) const{
    return search(root,  k) != nil;
}

// getValue()
// Returns a reference to the value corresponding to key k.
// Pre: contains(k)
valType& Dictionary::getValue(keyType k) const{
    Node* N = search(root, k);

    if (N == nil){
        throw std::logic_error("Dictionary: getValue(): key not found");
    }

    return N->val;
}

// hasCurrent()
// Returns true if the current iterator is defined, and returns false 
// otherwise.
bool Dictionary::hasCurrent() const{
    return (current != nil); 
}

// currentKey()
// Returns the current key.
// Pre: hasCurrent() 
keyType Dictionary::currentKey() const{
    if (!hasCurrent()){
        throw std::logic_error("Dictionary: currentKey(): current undefined");
    }
    return current->key; 
}

// currentVal()
// Returns a reference to the current value.
// Pre: hasCurrent()
valType& Dictionary::currentVal() const{
    if (!hasCurrent()){
        throw std::logic_error("Dictionary: currentVal(): current undefined");
    }
    return current->val; 
}


// Manipulation procedures -------------------------------------------------

// clear()
// Resets this Dictionary to the empty state, containing no pairs.
void Dictionary::clear(){
    if (root != nil) postOrderDelete(root);

    root = nil;
    current = nil;
    num_pairs = 0; 
}

// setValue()
// If a pair with key==k exists, overwrites the corresponding value with v, 
// otherwise inserts the new pair (k, v).
void Dictionary::setValue(keyType k, valType v){
    Node* y = nil;
    Node* x = root; 

    while (x != nil){
        y = x;

        if (x->key == k){
            x->val = v;
            return;
        }
        else if (k < x->key){
            x = x->left;
        }
        else {
            x = x->right;
        }
    }

    Node* A = new Node(k, v);
    A->parent = y;
    A->left = nil;
    A->right = nil;
    A->color = RED; 

    if (y == nil){
        root = A;
    } else if (k < y->key){
        y->left = A;
    } else {
        y->right = A;
    }

    num_pairs++; 
    RB_InsertFixUp(A); 
}

// remove()
// Deletes the pair for which key==k. If that pair is current, then current
// becomes undefined.
// Pre: contains(k).
void Dictionary::remove(keyType k){
    Node* d = search(root, k); // delete node

    if (d == nil){ 
        throw std::logic_error("Dictionary: remove(): key does not exist"); 
    }
    if (current == d){ current = nil; }

    RB_Delete(d);
}

// begin()
// If non-empty, places current iterator at the first (key, value) pair
// (as defined by the order operator < on keys), otherwise does nothing. 
void Dictionary::begin(){
    if (size() == 0){ return; }
    current = root;
    while (current->left != nil){
        current = current->left; 
    }
}

// end()
// If non-empty, places current iterator at the last (key, value) pair
// (as defined by the order operator < on keys), otherwise does nothing. 
void Dictionary::end(){
    if (size() == 0){ return; }
    current = root;
    while (current->right != nil){
        current = current->right; 
    }
}

// next()
// If the current iterator is not at the last pair, advances current 
// to the next pair (as defined by the order operator < on keys). If 
// the current iterator is at the last pair, makes current undefined.
// Pre: hasCurrent()
void Dictionary::next(){
    if (!hasCurrent()){ 
        throw std::logic_error("Dictionary: next(): current undefined"); 
    }
    
    if (current->right != nil){ // right subtree exists
        current = current->right;
        while (current->left != nil){
            current = current->left;
        }  
    }
    else { // no right subtree, move up tree until come from left
        Node* p = current->parent;
        while (p != nil && current == p->right){
            current = p;
            p = p->parent;
        }
        current = p;
    }
}

// prev()
// If the current iterator is not at the first pair, moves current to  
// the previous pair (as defined by the order operator < on keys). If 
// the current iterator is at the first pair, makes current undefined.
// Pre: hasCurrent()
void Dictionary::prev(){
    if (!hasCurrent()){ 
        throw std::logic_error("Dictionary: prev(): current undefined"); 
    }
    
    if (current->left != nil){ // left subtree exists
        current = current->left;
        while (current->right != nil){
            current = current->right;
        }  
    }
    else { // no left subtree, move up tree until come from right
        Node* p = current->parent;
        while (p != nil && current == p->left){
            current = p;
            p = p->parent;
        }
        current = p;
    }
}


// Other Functions ---------------------------------------------------------

// to_string()
// Returns a string representation of this Dictionary. Consecutive (key, value)
// pairs are separated by a newline "\n" character, and the items key and value 
// are separated by the sequence space-colon-space " : ". The pairs are arranged 
// in order, as defined by the order operator <.
std::string Dictionary::to_string() const{
    std::string s = "";
    inOrderString(s, root);
    return s; 
}

// pre_string()
// Returns a string consisting of all keys in this Dictionary. Consecutive
// keys are separated by newline "\n" characters. The key order is given
// by a pre-order tree walk.
std::string Dictionary::pre_string() const{
    std::string s = "";
    preOrderString(s, root);
    return s;
}

// equals()
// Returns true if and only if this Dictionary contains the same (key, value)
// pairs as Dictionary D.
bool Dictionary::equals(const Dictionary& D) const{
    return (this->to_string() == D.to_string());
}


// Overloaded Operators ----------------------------------------------------

// operator<<()
// Inserts string representation of Dictionary D into stream, as defined by
// member function to_string().
std::ostream& operator<<( std::ostream& stream, Dictionary& D ){
    stream << D.to_string();
    return stream; 
}

// operator==()
// Returns true if and only if Dictionary A equals Dictionary B, as defined
// by member function equals(). 
bool operator==( const Dictionary& A, const Dictionary& B ){
    return A.equals(B);
}

// operator=()
// Overwrites the state of this Dictionary with state of D, and returns a
// reference to this Dictionary.
Dictionary& Dictionary::operator=( const Dictionary& D ){
    if (this != &D){
        clear();
        preOrderCopy(D.root, D.nil);
        num_pairs = D.num_pairs;
    }
    return *this; 
}
