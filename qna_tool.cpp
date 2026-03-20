#include <assert.h>
#include <sstream>
#include "qna_tool.h"

using namespace std;

int Height(DNode *root)
{
    if (root == nullptr)
        return -1;
    return root->height;
}

int ggetBalance(DNode *N)
{
    if (N == nullptr)
        return 0;
    return Height(N->left) - Height(N->right);
}

DNode *rr(DNode *a)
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
    a->height = max(Height(a->left), Height(a->right)) + 1;
    b->height = max(Height(b->left), Height(b->right)) + 1;
    return b;
}

DNode *lr(DNode *a)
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
    a->height = max(Height(a->left),
                    Height(a->right)) +
                1;
    b->height = max(Height(b->left),
                    Height(b->right)) +
                1;
    return b;
}
bool SearchNode(DNode *r, string x)
{
    DNode *m = r;
    while (m != nullptr)
    {
        if (m->t > x)
        {
            m = m->left;
        }
        else if (m->t < x)
        {
            m = m->right;
        }
        else
        {
            return true;
        }
    }
    return false;
};

DNode *insertrootnode(DNode *node, string key, DNode *parent)
{
    if (node == nullptr)
    {
        DNode *created = new DNode(key);
        created->par = node;
        return created;
    }

    if (key < node->t)
    {
        node->left = insertrootnode(node->left, key, node);
    }

    else if (key > node->t)
    {
        node->right = insertrootnode(node->right, key, node);
    }
    else
    {
        node->count++;
        return node;
    }

    node->height = 1 + max(Height(node->left),
                           Height(node->right));

    int balance = ggetBalance(node);

    if (balance > 1 && key < node->left->t)
        return rr(node);

    if (balance < -1 && key > node->right->t)
        return lr(node);

    if (balance > 1 && key > node->left->t)
    {
        node->left = lr(node->left);
        return rr(node);
    }

    // Right Left Case
    if (balance < -1 && key < node->right->t)
    {
        node->right = rr(node->right);
        return lr(node);
    }
    return node;
};

void des(DNode *node)
{
    if (node)
    {
        des(node->right);
        des(node->left);
        delete node;
    }
}
QNA_tool::QNA_tool()
{
    Dict *WordTable = new Dict();
}

QNA_tool::~QNA_tool()
{
    // WordTable.~Dict();
    for (int i = 0; i < ParaTable.size(); i++)
    {
        if (ParaTable[i].size() == 0)
        {
            continue;
        }
        for (int j = 0; j < ParaTable[i].size(); j++)
        {
            if (ParaTable[i][j].size() == 0)
            {
                continue;
            }
            for (int h = 0; h < ParaTable[i][j].size(); h++)
            {
                if (ParaTable[i][j][h] != nullptr)
                {
                    des(ParaTable[i][j][h]);
                }
            }
        }
    }
    return;
}
vector<string> splitter(string sentence)
{
    vector<string> vec;
    int k = 0;
    string p = "";
    //. , - : ! " ' ( ) ? — [ ] “ ” ‘ ’ ˙ ; @
    while (k < sentence.size())
    {
        if (sentence[k] == '.' || sentence[k] == ',' || sentence[k] == '-' || sentence[k] == ':' || sentence[k] == '!' || sentence[k] == '(' || sentence[k] == ')' || sentence[k] == '?' || sentence[k] == '-' || sentence[k] == '[' || sentence[k] == ']' || sentence[k] == '"' || sentence[k] == '\'' || sentence[k] == ';' || sentence[k] == '@' || sentence[k] == ' ')
        {
            if (p == "")
            {
                k++;
                continue;
            }
            else
            {
                vec.push_back(p);
                p = "";
                k++;
            }
        }
        else
        {
            p += tolower(sentence[k]);
            k++;
        }
    }
    if (p != "")
    {
        vec.push_back(p);
    }
    return vec;
}

double scorer(string word, int c)
{
    if (word == "")
    {
        return 0;
    }
    fstream m;
    int s = word.size();
    string line, count = "";
    m.open("unigram_freq.csv", ios::in);
    getline(m, line);
    while (getline(m, line))
    {
        bool og = false;
        for (int i = 0; i < s; i++)
        {
            if (line[i] != word[i] && line[i] != word[i] + 32)
            {
                og = true;
                break;
            }
        }
        if (og || line[s] != ',')
        {
            continue;
        }
        else
        {
            for (long unsigned int j = s + 1; j < line.size(); j++)
            {
                count.push_back(line[j]);
            }
            return (1 + c) / (1 + stof(count));
        }
    }
    return (1 + c);
}
void lowerr(string &word)
{
    for (int i = 0; i < word.size(); i++)
    {
        if (word[i] >= 'A' && word[i] <= 'Z')
        {
            word[i] = tolower(word[i]);
        }
    }
}
void QNA_tool::insert_sentence(int book_code, int page, int paragraph, int sentence_no, string sentence)
{
    vector<string> tab = splitter(sentence);
    WordTable.insert_sentence(book_code, page, paragraph, sentence_no, sentence);
    vector<vector<DNode *>> v;
    vector<DNode *> m;
    vector<vector<vector<string>>> a;
    vector<vector<string>> b;
    vector<string> c;
    while (ParaTable.size() <= book_code)
    {
        ParaTable.push_back(v);
        AddTable.push_back(a);
    }
    while (ParaTable[book_code].size() <= page)
    {
        ParaTable[book_code].push_back(m);
        AddTable[book_code].push_back(b);
    }
    // ParaTable[book_code][page];
    while (ParaTable[book_code][page].size() <= paragraph)
    {
        ParaTable[book_code][page].push_back(nullptr);
        AddTable[book_code][page].push_back(c);
    }
    for (int i = 0; i < tab.size(); i++)
    {
        ParaTable[book_code][page][paragraph] = insertrootnode(ParaTable[book_code][page][paragraph], tab[i], nullptr);
        AddTable[book_code][page][paragraph].push_back(sentence);
    }
}

void merge(std::vector<Para_score *> &arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<Para_score *> L(n1);
    std::vector<Para_score *> R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i]->score >= R[j]->score)
        { // Modified comparison for descending order
            arr[k] = L[i];
            i++;
        }
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Merge sort function in descending order
void mergeSort(std::vector<Para_score *> &arr, int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

Node *QNA_tool::get_top_k_para(string question, int k)
{
    vector<string> v = splitter(question);
    vector<Para_score *> table2;
    // cout << "parascore ho rah hai" << endl;
    for (int i = 0; i < ParaTable.size(); i++)
    {
        if (ParaTable[i].size() == 0)
        {
            continue;
        }
        for (int j = 0; j < ParaTable[i].size(); j++)
        {
            if (ParaTable[i][j].size() == 0)
            {
                continue;
            }
            for (int h = 0; h < ParaTable[i][j].size(); h++)
            {
                double sr = 0;
                for (int y = 0; y < v.size(); y++)
                {
                    // if(SearchNode(ParaTable[i][j][h],v[y]) == true){
                    DNode *ptr = ParaTable[i][j][h];
                    while (ptr != nullptr)
                    {
                        if (ptr->t < v[y])
                        {
                            ptr = ptr->right;
                        }
                        else if (ptr->t > v[y])
                        {
                            ptr = ptr->left;
                        }
                        else
                        {
                            int k = WordTable.get_word_count(ptr->t);
                            double src = scorer(ptr->t, k);
                            sr += (src * (ptr->count));
                            break;
                        }
                        // }
                    }
                    // double src = scorer(ptr->t, 0);
                    // sr += (src * (ptr->count));
                }
                Para_score *ps = new Para_score(i, j, h);
                ps->score = sr;
                table2.push_back(ps);
                // int t = 0;
                // for(t;t<table2.size();t++){
                //     if(table2[t]->score < sr){
                //         break;
                //     }
                // }
                // table2.insert(table2.begin() + t,ps);
            }
        }
    }
    int size = table2.size();
    mergeSort(table2, 0, size - 1);
    Node *kj = new Node();
    Node *head = kj;
    if (table2.size() >= k)
    {
        int m = 0;
        while (m < k)
        {
            Para_score *pa = table2[m];
            Node *a = new Node(pa->b_code, pa->pg, pa->par_no, -1, -1);
            kj->right = a;
            kj->left = nullptr;
            kj = a;
            m++;
        }
        kj->right = nullptr;
        for (auto p : table2)
        {
            delete p;
        }
        table2.clear();
        return head->right;
    }
    return head->right;
}
bool checker(vector<string> v, string s)
{
    for (auto &x : v)
    {
        if (x == s)
        {
            return true;
        }
    }
    return false;
}
bool charcheck(char w)
{
    if ((w >= 48 && w <= 57) ||
        (w >= 65 && w <= 90) ||
        (w >= 97 && w <= 122))
    {
        return false;
    }
    else
    {
        return true;
    }
}
void QNA_tool::query(string question, string filename)
{
    // Implement your function here
    std::cout << "Q: " << question << std::endl;
    string sentence = question;
    vector<string> vs;
    int k = 0;
    string p = "";
    //. , - : ! " ' ( ) ? — [ ] “ ” ‘ ’ ˙ ; @
    while (k < sentence.size())
    {
        if (sentence[k] == '.' || sentence[k] == ',' || sentence[k] == '-' || sentence[k] == ':' || sentence[k] == '!' || sentence[k] == '(' || sentence[k] == ')' || sentence[k] == '?' || sentence[k] == '-' || sentence[k] == '[' || sentence[k] == ']' || sentence[k] == '"' || sentence[k] == '\'' || sentence[k] == ';' || sentence[k] == '@' || sentence[k] == ' ')
        {
            if (p == "")
            {
                k++;
                continue;
            }
            else
            {
                vs.push_back(p);
                p = "";
                k++;
            }
        }
        else
        {
            p += sentence[k];
            k++;
        }
    }
    if (p != "")
    {
        vs.push_back(p);
    }
    string passer = "";
    vector<string> tabular;
    vector<string> kiss = {"this", "This", "and", "And", "is", "A", "An", "of", "a", "an", "You", "you", "i", "I", "if", "If", "it", "It", "they", "They", "we", "We", "us", "he", "she", "that", "to", "be", "the"};
    for (auto &x : vs)
    {
        if (checker(kiss, x) == false)
        {
            if (x.size() > 10)
            {
                for (int u = 0; u < 30; u++)
                {
                    tabular.push_back(x);
                }
            }
            else if (x.size() == 1)
            {
                continue;
            }
            else
            {
                for (int t = 0; t < x.size(); t++)
                {
                    if (isdigit(x[t]) || isupper(x[t] || charcheck(x[t])))
                    {
                        int y = WordTable.get_word_count(x);
                        y = (30 - (y / 1000));
                        if (y < 0)
                        {
                            y = 1;
                        }
                        for (int g = 0; g < y; g++)
                        {
                            tabular.push_back(x);
                        }
                        break;
                    }
                }
                tabular.push_back(x);
            }
        }
    }
    for (int i = 0; i < tabular.size(); i++)
    {
        passer.append(tabular[i]);
        passer.append(" ");
    }
    lowerr(question);
    query_llm("api_call.py", get_top_k_para(passer, 10), 10, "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", question);
}
void order(DNode *v, string &k)
{
}

std::string QNA_tool::get_paragraph(int book_code, int page, int paragraph)
{

    // cout << "Book_code: " << book_code << " Page: " << page << " Paragraph: " << paragraph << endl;

    // std::string filename = "mahatma-gandhi-collected-works-volume-";
    // filename += to_string(book_code);
    // filename += ".txt";

    // std::ifstream inputFile(filename);

    // std::string tuple;
    // std::string sentence;

    // if (!inputFile.is_open())
    // {
    //     std::cerr << "Error: Unable to open the input file " << filename << "." << std::endl;
    //     exit(1);
    // }

    string res = "";

    // while (std::getline(inputFile, tuple, ')') && std::getline(inputFile, sentence))
    // {
    //     // Get a line in the sentence
    //     tuple += ')';

    //     int metadata[5];
    //     std::istringstream iss(tuple);

    //     // Temporary variables for parsing
    //     std::string token;

    //     // Ignore the first character (the opening parenthesis)
    //     iss.ignore(1);

    //     // Parse and convert the elements to integers
    //     int idx = 0;
    //     while (std::getline(iss, token, ','))
    //     {
    //         // Trim leading and trailing white spaces
    //         size_t start = token.find_first_not_of(" ");
    //         size_t end = token.find_last_not_of(" ");
    //         if (start != std::string::npos && end != std::string::npos)
    //         {
    //             token = token.substr(start, end - start + 1);
    //         }

    //         // Check if the element is a number or a string
    //         if (token[0] == '\'')
    //         {
    //             // Remove the single quotes and convert to integer
    //             int num = std::stoi(token.substr(1, token.length() - 2));
    //             metadata[idx] = num;
    //         }
    //         else
    //         {
    //             // Convert the element to integer
    //             int num = std::stoi(token);
    //             metadata[idx] = num;
    //         }
    //         idx++;
    //     }

    //     if (
    //         (metadata[0] == book_code) &&
    //         (metadata[1] == page) &&
    //         (metadata[2] == paragraph))
    //     {
    //         res += sentence;
    //     }
    // }
    // inputFile.close();
    vector<string> ml = AddTable[book_code][page][paragraph];
    for (int i = 0; i < ml.size(); i++)
    {
        res.append(ml[i]);
    }
    return res;
}

void QNA_tool::query_llm(string filename, Node *root, int k, string API_KEY, string question)
{

    // first write the k paragraphs into different files

    Node *traverse = root;
    int num_paragraph = 0;

    while (num_paragraph < k)
    {
        assert(traverse != nullptr);
        string p_file = "paragraph_";
        p_file += to_string(num_paragraph);
        p_file += ".txt";
        // delete the file if it exists
        remove(p_file.c_str());
        ofstream outfile(p_file);
        string paragraph = get_paragraph(traverse->book_code, traverse->page, traverse->paragraph);
        assert(paragraph != "$I$N$V$A$L$I$D$");
        outfile << paragraph;
        outfile.close();
        traverse = traverse->right;
        num_paragraph++;
    }

    // write the query to query.txt
    ofstream outfile("query.txt");
    outfile << "These are the excerpts from Mahatma Gandhi's books.\nOn the basis of this, ";
    outfile << question;
    // You can add anything here - show all your creativity and skills of using ChatGPT
    /*********************************************************************************/

    outfile.close();
    /*********************************************************************************/
    // you do not need to necessarily provide k paragraphs - can configure yourself

    // python3 <filename> API_KEY num_paragraphs query.txt
    string command = "python3 ";
    command += filename;
    command += " ";
    command += API_KEY;
    command += " ";
    command += to_string(k);
    command += " ";
    command += "query.txt";

    system(command.c_str());
    return;
}

// int main()
// {
//     QNA_tool *a = new QNA_tool();
//     a->insert_sentence(1, 1, 1, 1, "I am horny");
//     // a->insert_sentence(1, 1, 1, 2, "you I i i i do");
//     // a->insert_sentence(1, 1, 2, 1, " I the grease i this i that done");
//     // a->insert_sentence(1, 1, 6, 1, " I the grease i and i this that done");
//     // cout << a->ParaTable[1][1][1]->t << endl;
//     // cout << a->get_top_k_para("What were the views of Mahatma on Partition?", 1)->paragraph << endl;
//     // cout << a->get_top_k_para("I", 2)->right->paragraph << endl;
//     a->~QNA_tool();
// }