// #include <string>
// #include <vector>
// #include <iostream>
// #include "Node.h"
// using namespace std;
// class SNode{
// public:
//     int bookcode;
//     int pg;
//     int para;
//     int s_no;
//     string s;
//     SNode(int book_code, int page, int paragraph, int sentence_no, string sentence){
//         bookcode = book_code;
//         pg = page;
//         para = paragraph;
//         s_no = sentence_no;
//         s = sentence;
//     }
// };
// class SearchEngine {
// private:
//     // You can add attributes/helper functions here

// public:
//     vector<SNode*> S_table;
//     /* Please do not touch the attributes and
//     functions within the guard lines placed below  */
//     /* ------------------------------------------- */
//     SearchEngine();

//     ~SearchEngine();

//     void insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence);

//     Node* search(string pattern, int& n_matches);

//     /* -----------------------------------------*/
// };

// Do NOT add any other includes
#include <string>
#include <vector>
#include <iostream>
#include "Node.h"
using namespace std;

class SearchEngine
{
private:
    // You can add attributes/helper functions here

public:
    /* Please do not touch the attributes and
    functions within the guard lines placed below  */
    /* ------------------------------------------- */
    SearchEngine();

    ~SearchEngine();

    void insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence);

    Node *search(string pattern, int &n_matches);

    /* -----------------------------------------*/
};