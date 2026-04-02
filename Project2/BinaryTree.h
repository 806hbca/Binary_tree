#pragma once

#include <vector>
#include <iostream>
#include <algorithm>

struct point {
    double value;
    point* left = nullptr;
    point* right = nullptr;
    point(double a) {
        value = a;
    }
    point() {};
};

class BinaryTree {
private:
    point* root;

    void clearTree(point* node) {
        if (node == nullptr) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

    // Вспомогательная функция для поиска минимального узла
    point* findMin(point* node) {
        while (node && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Рекурсивная функция удаления
    point* deleteNode(point* node, double value) {
        if (node == nullptr) return nullptr;

        if (value < node->value) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->value) {
            node->right = deleteNode(node->right, value);
        }
        else {
            // Узел с одним потомком или без потомков
            if (node->left == nullptr) {
                point* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                point* temp = node->left;
                delete node;
                return temp;
            }

            // Узел с двумя потомками: находим минимальный в правом поддереве
            point* temp = findMin(node->right);

            // Копируем значение минимального узла
            node->value = temp->value;

            // Удаляем минимальный узел
            node->right = deleteNode(node->right, temp->value);
        }
        return node;
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { clearTree(root); }

    bool remove(double value) {
        if (!contains(value)) return false;
        root = deleteNode(root, value);
        return true;
    }

    void insert(double value) {
        if (root == nullptr) {
            root = new point();
            root->value = value;
            return;
        }

        point* current = root;
        while (true) {
            if (value < current->value) {
                if (current->left == nullptr) {
                    current->left = new point(value);
                    break;
                }
                current = current->left;
            }
            else {
                if (current->right == nullptr) {
                    current->right = new point(value);
                    break;
                }
                current = current->right;
            }
        }
    }

    bool contains(double value) {
        point* current = root;
        while (current != nullptr) {
            if (value == current->value) return true;
            current = value < current->value ? current->left : current->right;
        }
        return false;
    }

    void print_1(point* a)
    {
        if (a != nullptr)
        {
            std::cout << a->value << "  ";
            print_1(a->left);
            print_1(a->right);
        }
    }
    void print_right()
    {
        print_1(root);
    }

    void print_2(point* a)
    {
        if (a != nullptr)
        {
            print_1(a->left);
            std::cout << a->value << "  ";
            print_1(a->right);
        }
    }
    void print_Sim()
    {
        print_2(root);
    }

    void print_3(point* a)
    {
        if (a != nullptr)
        {
            print_1(a->left);
            print_1(a->right);
            std::cout << a->value << "  ";
        }
    }
    void print_Obr()
    {
        print_3(root);
    }

    point* getRoot() { return root; }


    void set_tree_sb_rec(std::vector<double>& mas, point* p, int n, int& j)
    {
        if (n == 1)
        {
            p->value = mas[j];
            j++;
            return;
        }
        else if (n == 2)
        {
            p->value = mas[j];
            p->left = new point();
            j++;
            set_tree_sb_rec(mas, p->left, n - 1, j);
        }
        else
        {
            p->value = mas[j];
            p->left = new point();
            p->right = new point();
            j++;
            set_tree_sb_rec(mas, p->left, n - n / 2 - 1, j);
            set_tree_sb_rec(mas, p->right, n / 2, j);
        }

    }

    void set_tree_sb(std::vector<double>& mas)
    {
        int j = 0;
        root = new point();

        set_tree_sb_rec(mas, root, mas.size(), j);
    }

    void convertToBalancedBST() {
        std::vector<double> elements;
        storeInOrder(root, elements); // Собираем элементы в порядке возрастания
        clearTree(root); // Очищаем текущее дерево
        std::sort(elements.begin(), elements.end());
        root = nullptr;
        buildBalancedBST(elements, 0, elements.size() - 1); // Строим новое
    }

    void storeInOrder(point* node, std::vector<double>& elements) {
        if (node == nullptr) return;
        storeInOrder(node->left, elements);
        elements.push_back(node->value);
        storeInOrder(node->right, elements);
    }

    // Вспомогательная функция для построения сбалансированного дерева
    void buildBalancedBST(const std::vector<double>& elements, int start, int end) {
        if (start > end) return;

        int mid = (start + end ) / 2;
        this->insert(elements[mid]);
        

        buildBalancedBST(elements, start, mid - 1);
        
        buildBalancedBST(elements, mid + 1, end);

    }

    
};