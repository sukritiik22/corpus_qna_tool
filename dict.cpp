// Do NOT add any other includes
#include "dict.h"
int hashval = 11013;

Dict::Dict(){
    for(int i=0;i<hashval;i++){
        table.push_back(nullptr);
    }
}
int height(DNode *root){
    if (root == nullptr)
        return -1;
    return root->height;
}

int upper(int a, int b){
    return (a > b) ? a : b;
}

int getBalance(DNode *N){
    if (N == nullptr)
        return 0;
    return height(N->left) - height(N->right);
}

DNode *rightRotate(DNode *a)
{
    DNode *b = a->left;
    DNode *Temp = b->right;
    DNode *parent = a->par;
    if (parent != nullptr)
    {
        if (parent->left == a)
        {
            parent->left = b;
        }
        else
        {
            parent->right = b;
        }
    }
    b->right = a;
    a->par = b;
    a->left = Temp;
    if (Temp != nullptr)
    {
        Temp->par = a;
    }
    b->par = parent;
    a->height = max(height(a->left), height(a->right)) + 1;
    b->height = max(height(b->left), height(b->right)) + 1;
    return b;
}

DNode *leftRotate(DNode *a)
{
    DNode *b = a->right;
    DNode *Temp = b->left;
    DNode *parent = a->par;
    if (parent != nullptr)
    {
        if (parent->left == a)
        {
            parent->left = b;
        }
        else
        {
            parent->right = b;
        }
    }
    b->left = a;
    a->par = b;
    a->right = Temp;
    if (Temp != nullptr)
    {
        Temp->par = a;
    }
    b->par = parent;
    a->height = max(height(a->left),
                    height(a->right)) +
                1;
    b->height = max(height(b->left),
                    height(b->right)) +
                1;
    return b;
}

DNode* insertroot(DNode* node,string key,DNode* parent){
    if (node == nullptr)
    {
        DNode *created = new DNode(key);
        created->par = node;
        return created;
    }

    if (key < node->t)
    {
        node->left = insertroot(node->left, key, node);
    }

    else if (key > node->t)
    {
        node->right = insertroot(node->right, key, node);
    }
    else
    {
        node->count++;
        return node;
    }

    node->height = 1 + max(height(node->left),
                           height(node->right));

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->t)
        return rightRotate(node);

    if (balance < -1 && key > node->right->t)
        return leftRotate(node);

    if (balance > 1 && key > node->left->t)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && key < node->right->t)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
};
bool searchNode(DNode* r,string x){
    DNode* m = r;
    while(m!=nullptr){
        if(m->t > x){
            m = m->left;
        }
        else if(m->t < x){
            m = m->right;
        }
        else{
            return true;
        }
    }
    return false;
};

int hashfunc(string word){
    int l = word.size()-1;
    int s = 0;int i = 0;
    vector<int> v{19, 31, 37, 11, 23, 29, 47, 13, 17, 43, 101};
    while (i<l){
        s += word[i]*(v[word[i]%11])*(v[10 - (word[i]%11)]);
        s -= v[word[i] % 3];
        s -= v[word[i]%5];
        s -= v[word[i]%7];
        i++;
    }
    s -= l;
    s = s%hashval;
    return s;
}
void Dict::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence){
    vector<string> s;
    int k = 0;
    string p = "";
    //. , - : ! " ' ( ) ? — [ ] “ ” ‘ ’ ˙ ; @
    //I am..happy.
    while(k < sentence.size()){
        if(sentence[k] == '.' ||sentence[k] == ',' ||sentence[k] == '-' ||sentence[k] == ':' ||sentence[k] == '!'
           ||sentence[k] == '('||sentence[k] == ')'||sentence[k] == '?'||sentence[k] == '-'
           ||sentence[k] == '['||sentence[k] == ']'||sentence[k] == '"'||sentence[k] == '\'' ||sentence[k] == ';'
           ||sentence[k] == '@'||sentence[k] == ' '){
            if(p==""){
                k++;
                continue;
            }
            else{
                s.push_back(p);
                p = "";
                k++;
            }
        }
        else{
            p += tolower(sentence[k]);
            k++;
        }
    }
    if(p!=""){
        s.push_back(p);
    }
    for(int i=0;i<s.size();i++){
        string w = s[i];
        int val = hashfunc(w);
        DNode *n = new DNode(w);
        table[val] = insertroot(table[val], n->t, nullptr);
    }
}
void lower(string &word){
    for(int i=0;i<word.size();i++){
        if(word[i]>='A' && word[i] <= 'Z'){
            word[i]=tolower(word[i]);
        }
    }
}

int Dict::get_word_count(string word){
    lower(word);
    int val = hashfunc(word);
    if(searchNode(table[val],word) == true){
        DNode* r = table[val];
        while(r != nullptr){
            if(r->t == word){return(r->count);}
            else if(r->t < word){r = r->right;}
            else{r = r->left;}
        }
        if(r==nullptr){
            return -1;
        }
    }
    else{
        return -1;
    }
    return -1;
}

void preorder(vector<couple> &v,DNode* r){
    if(r==nullptr){
        return;
    }
    else{
        couple c(r->t,r->count);
        v.push_back(c);
        preorder(v,r->left);
        preorder(v,r->right);
        return;
    }
}
void destoryeroftheworlds(DNode *node){
    if (node)
    {
        destoryeroftheworlds(node->right);
        destoryeroftheworlds(node->left);
        delete node;
    }
}
Dict::~Dict(){
    for (int i = hashval - 1; i >= 0; i--){
        if(table[i] != nullptr){
            destoryeroftheworlds(table[i]);
            table[i] = nullptr;
        }
    }
}

void Dict::dump_dictionary(string filename)
{
    std::ofstream outputFile(filename.c_str());
    if (!outputFile.is_open()){
        std::cerr << "Error opening the file: " << filename << std::endl;
        return;
    }
    vector<couple> Entries;
    for (int i = 0; i < hashval; i++)
    {
        if (table[i] != nullptr)
        {
            preorder(Entries, table[i]);
        }
    }
    for (couple &entry : Entries)
    {
        outputFile << entry.word << ", " << entry.count << "\n";
    }
    outputFile.close();
}

// int main(){
//     Dict* k = new Dict();
//     k->insert_sentence(1,1,1,1,"I am o fucking horny");
//     cout<<"done"<<endl;
//     cout<< k->table[0]->left->t << endl;
//     cout << k->table[0]->right->t << endl;
// }