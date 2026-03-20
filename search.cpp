// #include "search.h"

// void lowerr(string &word){
//     for (int i = 0; i < word.size(); i++){
//         if (word[i] >= 'A' && word[i] <= 'Z'){
//             word[i] = tolower(word[i]);
//         }
//     }
// }
// SearchEngine::SearchEngine(){
//     S_table = {};
// }

// SearchEngine::~SearchEngine(){
//     for(int i=0;i<S_table.size();i++){
//         delete(S_table[i]);
//         S_table[i] = nullptr;
//     }
// }
// void prep(string& pat,vector<int>& arr) {
//     arr[0] = 0;
//     int len = 0;int k = 1;
//     while (k < pat.size()) {
//         if (pat[k] != pat[len]) {
//             if (len != 0) {
//                 len = arr[len - 1];
//             } else {
//                 arr[k] = 0;
//                 k++;
//             }
//         } else {
//             len++;
//             arr[k] = len;
//             k++;
//         }
//     }
// }
// void SearchEngine::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence){
//     lowerr(sentence);
//     SNode* p = new SNode(book_code,page,paragraph,sentence_no,sentence);
//     S_table.push_back(p);
//     return;
// }

// Node* SearchEngine::search(string pattern, int& n_matches) {
//     lowerr(pattern);
//     vector<Node*> v;
//     string pat = pattern;
//     for (int tt = 0; tt < S_table.size(); tt++) {
//         SNode *k = S_table[tt];
//         int b_code = k->bookcode;
//         int pg = k->pg;
//         int para = k->para;
//         int s_no = k->s_no;
//         string txt = k->s;
//         vector<int> arr;
//         for(int g = 0;g<pat.size();g++){
//             arr.push_back(NULL);
//         }
//         prep(pat, arr);
//         int p1 = 0;int p2 = 0;
//         while ((pat.size() - p2)<=(txt.size() - p1)) {
//             if (pat[p2] == txt[p1]) {
//                 p2++;p1++;
//             }
//             else{
//                 if (p2 == pat.size()) {
//                     Node* n = new Node(b_code,pg,para,s_no,(p1-p2));
//                     n_matches++;
//                     v.push_back(n);
//                     p2 = arr[p2 - 1];
//                 } else if (p1 < txt.size() && pat[p2] != txt[p1]) {
//                     if (p2 != 0) {
//                         p2 = arr[p2 - 1];
//                     } else {
//                         p1++;
//                     }
//                 }
//             }
//         }
//     }
//     for(int i=0;i<v.size();i++){
//         if(i==0){
//             if(v.size()==1){
//                 v[i]->left=nullptr;
//                 v[i]->right=nullptr;
//             }else{
//                 v[i]->left = nullptr;
//                 v[i]->right = v[i + 1];
//             }

//         }
//         else if(i==(v.size()-1)){
//             v[i]->left = v[i-1];
//             v[i]->right = nullptr;
//         }
//         else{
//             v[i]->left = v[i-1];
//             v[i]->right = v[i+1];
//         }
//     }
//     if(v.size()==0){
//         return nullptr;
//     }
//     return v[0];
// }

// Do NOT add any other includes
#include "search.h"

SearchEngine::SearchEngine()
{
    // Implement your function here
}

SearchEngine::~SearchEngine()
{
    // Implement your function here
}

void SearchEngine::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence)
{
    // Implement your function here
    return;
}

Node *SearchEngine::search(string pattern, int &n_matches)
{
    // Implement your function here
    return nullptr;
}