#include <iostream>
#include <vector>
#include <fstream>
#include <map>
#include <stdio.h>
using namespace std;

class node
{
    public:
    int v;
    char ch;
};

class huffman_tree_node
{
    public:
    huffman_tree_node() { left = NULL; right = NULL; }
    node n;
    huffman_tree_node *left;
    huffman_tree_node *right;
};

class huffman_tree
{
    public:
    huffman_tree()
    {
        n.v = 0;
        n.ch = '\0';
        fin_c = NULL;
        fout_c = NULL;
    }
    ~huffman_tree()
    {
        if(tree.size() == 1)
        {
            huffman_tree_delete(tree[0]);
        }
    }
    int code(string filename_in, string filename_out)
    {
        string str = "П";
        int ih = 0;
        if(filename_in.empty() || filename_out.empty())
        {
            cout << "Передана пустая строка (Ожидалось имя файла)" << endl;
            return -1;
        }
        fin_c = fopen(filename_in.c_str(), "rb");
        if(fin_c == NULL)
        {
            cout << "Файл \"" + filename_in + "\" не найден" << endl;
            return -1;
        }
        fout_c = fopen(filename_out.c_str(), "wb");
        if(fout_c == NULL)
        {
            cout << "Файл \"" + filename_out + "\" не найден" << endl;
            return -1;
        }
        count_elements();
        search_min();
        create_hoffman_tree();
        fclose(fin_c);
        fin_c = fopen(filename_in.c_str(), "rb");
        write_output_code();
        fclose(fin_c);
        fclose(fout_c);
        return 0;
    }

    int decode(string filename_in, string filename_out)
    {
        if(filename_in.empty() || filename_out.empty())
        {
            cout << "Передана пустая строка (Ожидалось имя файла)" << endl;
            return -1;
        }
        fin_c = fopen(filename_in.c_str(), "rb");
        if(fin_c == NULL)
        {
            cout << "Файл \"" + filename_in + "\" не найден" << endl;
            return -1;
        }
        fout_c = fopen(filename_out.c_str(), "wb");
        if(fout_c == NULL)
        {
            cout << "Файл \"" + filename_out + "\" не найден" << endl;
            return -1;
        }
        read_huffman_tree();
        decode_file();
        fclose(fin_c);
        return 0;
    }
    private:
    void count_elements()       //считает частоту каждого элемента в тексте
    {
        int i = 0, j = 0;
        char ch = '\0';
        while((ch = fgetc(fin_c)) != EOF)
        {
            for(j = 0; j < i; j++)
            {
                if(nnode[j].ch == ch)
                {
                    nnode[j].v++;
                    break;
                }
            }
            if(j == i)
            {
                n.ch = ch;
                n.v = 1;
                nnode.push_back(n);
                i++;
            }
        }
    }
    void search_min()       //перетаскивает из вектора <node> nnode в вектор <huffman_tree_node *> tree элементы от минимальной частоты, до максимальной
    {
        int min = 0, min_i = 0;
        huffman_tree_node *new_node;
        vec_size = 0;
        while(!nnode.empty())
        {
            new_node = new huffman_tree_node;
            auto iter = nnode.cbegin();
            min = nnode.front().v;
            min_i = 0;
            for(vec_size = 1; vec_size < nnode.size(); vec_size++)
            {
                if(nnode[vec_size].v < min)
                {
                    min = nnode[vec_size].v;
                    min_i = vec_size;
                }
            }
            new_node->n = nnode[min_i];
            tree.push_back(new_node);
            nnode.erase(iter + min_i);
        }
    }

    void create_hoffman_tree()      //создает дерево Хоффмана из отсортированных элементов в векторе tree
    {
        int i;
        huffman_tree_node *left, *right, *root;
        vec_size = tree.size();
        while(vec_size > 1)
        {
            left = tree[0];
            right = tree[1];
            root = new huffman_tree_node;
            auto iter = tree.cbegin();
            left->n.v = tree[0]->n.v;
            left->n.ch = tree[0]->n.ch;
            right->n.v = tree[1]->n.v;
            right->n.ch = tree[1]->n.ch;
            root->n.v = left->n.v + right->n.v;
            root->n.ch = '\0';
            root->left = left;
            root->right = right;
            tree.erase(iter, iter + 2);
            for(i = 0; (tree.begin() + i) < tree.end(); i++)
            {
                if(tree[i]->n.v > root->n.v)
                {
                    tree.insert(tree.begin() + i, root);
                    break;
                }
            }
            if((tree.begin() + i) == tree.end())
                tree.push_back(root);
            tree.resize(vec_size - 1);
            vec_size = tree.size();
            right = NULL;
            left = NULL;
        }
    }
    void recursive_watch_tree(huffman_tree_node *node)   //Обход и вывод листов дерева
    {
        if(node->n.ch != '\0')
        {
            cout << node->n.ch << "* ";
            return;
        }
        cout << " l ";
        recursive_watch_tree(node->left);
        cout << " r ";
        recursive_watch_tree(node->right);
    }
    void recursive_tree(huffman_tree_node *node, unsigned int res, int high)   //Обход и запись листов дерева в файл(для возможности декодирования)
    {
        if(node->n.ch != '\0')
        {
            res += (high << 24);
            fwrite(&node->n.ch, sizeof(char), 1, fout_c);
            fwrite(&res, sizeof(unsigned int), 1, fout_c);
            return;
        }
        res = res << 1;
        high++;
        recursive_tree(node->left, res, high);
        recursive_tree(node->right, res + 1, high);
    }
    void recursive_search(huffman_tree_node *node, unsigned int *res_ans, unsigned int *high_ans, int res, int high, char sim)  //Поиск нужного узла в дереве по символу
    {
        if(node->n.ch == sim)
        {
            *res_ans = res;
            *high_ans = high;
            return;
        }
        else if(node->n.ch != '\0')
            return;
        res = res << 1;
        high++;
        recursive_search(node->left, res_ans, high_ans, res, high, sim);
        recursive_search(node->right, res_ans, high_ans, res + 1, high, sim);
    }
    void write_output_code() //Запись в файл кода дерева Хаффмана и кода исходного файла
    {
        char sim = ' ';
        unsigned int res, high, sum_high, buff;
        buff = res = high = sum_high = 0;
        recursive_tree(tree[0], 0, 0);
        res = UINT32_MAX;
        fwrite(&sim, sizeof(char), 1, fout_c);
        fwrite(&res, sizeof(unsigned int), 1, fout_c); //Разделитель между деревом и кодом файла
        res = 0;

        while((sim = fgetc(fin_c)) != EOF)
        {
            recursive_search(tree[0], &res, &high, 0, 0, sim);
            if((sum_high + high) <= 32)
            {
                buff = buff << high;
                buff += res;
                sum_high += high;
            }
            else
            {
                unsigned int k = 32 - sum_high, mask = 1;
                buff = buff << k;
                buff += (res >> (high - k));
                fwrite(&buff, sizeof(unsigned int), 1, fout_c);
                sum_high = 0;
                buff = 0;
                for(unsigned int i = 1; i < (high - k); i++)
                    mask *= 2;
                while(mask)
                {
                    buff += (res & mask);
                    sum_high++;
                    if(mask == 1)
                        break;
                    mask = mask / 2;
                }
            }
        }
        if(sum_high != 0)
        {
            buff = buff << (32 - sum_high);
            fwrite(&sum_high, sizeof(int), 1, fout_c);
            fwrite(&buff, sizeof(unsigned int), 1, fout_c);
        }
    }

    void read_huffman_tree() //Чтение дерева Хаффмана из файла и его сохранение в словарь map
    {
        char sim = '\0';
        unsigned int value = 0;
        while((fread(&sim, sizeof(char), 1, fin_c)) == 1)
        {
            fread(&value, sizeof(unsigned int), 1, fin_c);
            if(sim == ' ' && value == UINT32_MAX)
                break;
            huffman_in_tree[value] = sim;
        }
    }

    void decode_file() //Декодирование файла на основе кодов Хаффмана
    {
        char str[4] = {'\0', '\0', '\0', '\0'};
        unsigned int buff, value, count_buff, count_value, mask, tmp;
        int index = 0, count_str = 0;
        buff = value = count_buff = tmp = 0;
        mask = 0x80000000;
        while(fread(&value, sizeof(unsigned int), 1, fin_c) == 1)
        {
            count_value = 32;
            if(value < 0x01000000)
            {
                count_value = value;
                if(fread(&value, sizeof(unsigned int), 1, fin_c) != 1)
                {
                    cout << "Данные повреждены." << endl;
                    return;
                }
            }
            while(count_value > 0)
            {
                buff = buff << 1;
                buff += ((value & mask) >> 31);
                value = value << 1;
                count_value--;
                count_buff++;
                tmp = (count_buff << 24) + buff;
                if(huffman_in_tree.count(tmp))
                {
                    if(huffman_in_tree[tmp] < 0)
                    {
                        if(index == 0)
                        {
                            for(int i = 128; i > 1; i /= 2)
                            {
                                if((huffman_in_tree[tmp] & i) == 0)
                                    break;
                                count_str++;
                            }
                            str[index] = huffman_in_tree[tmp];
                            index++;
                        }
                        else
                        {
                            if(index < count_str)
                            {
                                str[index] = huffman_in_tree[tmp];
                                index++;
                                if(index == count_str)
                                {
                                    fprintf(fout_c, "%s", str);
                                    for(int i = 0; i < 4; i++)
                                        str[i] = '\0';
                                    index = 0;
                                    count_str = 0;
                                }
                            }
                            else
                            {
                                cout << "Целостность данных нарушена. Декодирование невозможно." << endl;
                                return;
                            }
                        }
                    }
                    else
                    {
                        if(index > 0 || count_str > 0)
                        {
                            cout << "Целостность данных нарушена. Декодирование невозможно." << endl;
                            return;
                        }
                        fprintf(fout_c, "%c", huffman_in_tree[tmp]);
                    }
                    buff = 0;
                    count_buff = 0;
                }
                if(count_buff >= 24)
                {
                    cout << "Ошибка при декодировании файла. Файл поврежден." << endl;
                    return ;
                }
            }
        }
    }

    void huffman_tree_delete(huffman_tree_node *node)
    {
        if(node->left != NULL)
            huffman_tree_delete(node->left);
        if(node->right != NULL)
            huffman_tree_delete(node->right);
        delete node;
    }

    FILE *fin_c;
    FILE *fout_c;
    vector <node> nnode;
    vector <huffman_tree_node *> tree;
    vector <int>::size_type vec_size;
    map <int, char> huffman_in_tree;
    huffman_tree_node treen;
    node n;
};

int main()
{
    huffman_tree t;
    t.code("test.txt", "s.txt");
    t.decode("s.txt", "test_decode.txt");
    return 0;
}