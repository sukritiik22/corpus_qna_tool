// Do NOT add any other includes
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
using namespace std;
class DNode{
public:
    string t;
    int count;
    int height;
    DNode* left;
    DNode* right;
    DNode* par;
    DNode(string k){
        t = k;
        count = 1;
        left= nullptr;right = nullptr;par = nullptr;
        height = 0;
    }
    DNode(){}
    ~DNode(){
        left = nullptr;
        right = nullptr;
        par = nullptr;
    }
};
class couple{
public:
    string word;
    int count;
    couple(string w,int c){
        word = w;
        count=c;
    }
};


class Dict {
private:
    // You can add attributes/helper functions here

public:
    vector<DNode*> table;

    /* Please do not touch the attributes and
    functions within the guard lines placed below  */
    /* ------------------------------------------- */
    Dict();

    ~Dict();

    void insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence);

    int get_word_count(string word);

    void dump_dictionary(string filename);

    /* -----------------------------------------*/
};