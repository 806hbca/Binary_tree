#pragma once
#include "BinaryTree.h"

namespace TreeVisualization {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;

    public ref class TreeForm : public Form {
    private:
        BinaryTree* tree;
        TextBox^ inputBox;
        Button^ addButton;
        Button^ clearButton;
        Button^ createButton;
        Button^ treefindButton;
        Button^ removeButton;
        Button^ findButton;
        Panel^ drawingPanel;

        void InitializeComponent() {
            this->Text = "Binary Tree Visualizer";
            this->Size = System::Drawing::Size(900, 600);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->DoubleBuffered = true;

            
            inputBox = gcnew TextBox();
            inputBox->Location = Point(20, 20);
            inputBox->Width = 100;

            addButton = gcnew Button();
            addButton->Text = "Add";
            addButton->Location = Point(130, 20);
            addButton->Click += gcnew EventHandler(this, &TreeForm::OnAddClicked);

            clearButton = gcnew Button();
            clearButton->Text = "Clear";
            clearButton->Location = Point(230, 20);
            clearButton->Click += gcnew EventHandler(this, &TreeForm::OnClearClicked);

            createButton = gcnew Button();
            createButton->Text = "Create bellance";
            createButton->Location = Point(330, 20);
            createButton->Click += gcnew EventHandler(this, &TreeForm::OnCreateClicked);

            treefindButton = gcnew Button();
            treefindButton->Text = "treefind";
            treefindButton->Location = Point(430, 20);
            treefindButton->Click += gcnew EventHandler(this, &TreeForm::OnTreefindClicked);

            findButton = gcnew Button();
            findButton->Text = "find";
            findButton->Location = Point(530, 20);
            findButton->Click += gcnew EventHandler(this, &TreeForm::OnFindClicked);

            removeButton = gcnew Button();
            removeButton->Text = "Remove";
            removeButton->Location = Point(630, 20);
            removeButton->Click += gcnew EventHandler(this, &TreeForm::OnRemoveClicked);
            
            drawingPanel = gcnew Panel();
            drawingPanel->Location = Point(0, 60);
            drawingPanel->Size = System::Drawing::Size(900, 540);
            drawingPanel->BackColor = Color::White;
            drawingPanel->Paint += gcnew PaintEventHandler(this, &TreeForm::OnPanelPaint);

            
            this->Controls->Add(inputBox);
            this->Controls->Add(createButton);
            this->Controls->Add(treefindButton);
            this->Controls->Add(removeButton);
            this->Controls->Add(findButton);
            this->Controls->Add(addButton);
            this->Controls->Add(clearButton);
            this->Controls->Add(drawingPanel);
        }

        void DrawTree(Graphics^ g, point* node, int x, int y, int hSpacing) {
            if (node == nullptr) return;

            const int nodeRadius = 20;
            Pen^ pen = gcnew Pen(Color::Black, 2);
            SolidBrush^ nodeBrush = gcnew SolidBrush(Color::LightBlue);
            SolidBrush^ textBrush = gcnew SolidBrush(Color::Black);

            // Draw connections to children
            if (node->left != nullptr) {
                int leftX = x - hSpacing;
                int leftY = y + 60;
                g->DrawLine(pen, x, y + nodeRadius, leftX, leftY - nodeRadius);
                DrawTree(g, node->left, leftX, leftY, hSpacing / 2);
            }

            if (node->right != nullptr) {
                int rightX = x + hSpacing;
                int rightY = y + 60;
                g->DrawLine(pen, x, y + nodeRadius, rightX, rightY - nodeRadius);
                DrawTree(g, node->right, rightX, rightY, hSpacing / 2);
            }

            
            g->FillEllipse(nodeBrush, x - nodeRadius, y - nodeRadius,
                nodeRadius * 2, nodeRadius * 2);
            g->DrawEllipse(pen, x - nodeRadius, y - nodeRadius,
                nodeRadius * 2, nodeRadius * 2);

            
            String^ text = node->value.ToString("0.##");
            System::Drawing::Font^ font = gcnew System::Drawing::Font("Arial", 10);
            SizeF textSize = g->MeasureString(text, font);
            g->DrawString(text, font, textBrush,
                x - textSize.Width / 2, y - textSize.Height / 2);
        }

        
        void OnAddClicked(Object^ sender, EventArgs^ e) {
            double value;
            if (Double::TryParse(inputBox->Text, value)) {
                tree->insert(value);
                drawingPanel->Refresh();
                inputBox->Clear();
            }
            else {
                MessageBox::Show("Please enter a valid number");
            }
        }

        void OnCreateClicked(Object^ sender, EventArgs^ e) {
            std::vector<double> mas = { 4,3,5,2,1,6,7,8,9,23,44,55,49,0.3,0.6, 5.8 };
            tree->set_tree_sb(mas);
            drawingPanel->Refresh();
        }

        void OnTreefindClicked(Object^ sender, EventArgs^ e) {
           
            tree->convertToBalancedBST();
            drawingPanel->Refresh();
        }

        void OnFindClicked(Object^ sender, EventArgs^ e) {

            double value;
            if (Double::TryParse(inputBox->Text, value)) {
                if (tree->contains(value))
                {
                    MessageBox::Show("Есть в дереве");
                }
                else
                {
                    MessageBox::Show("Нет в дереве");
                }
                inputBox->Clear();
            }
            else {
                MessageBox::Show("Please enter a valid number");
            }
        }

        void OnRemoveClicked(Object^ sender, EventArgs^ e) {
            double value;
            if (Double::TryParse(inputBox->Text, value)) {
                if (tree->remove(value)) {
                    
                    MessageBox::Show("Элемент удалён");
                    drawingPanel->Refresh();
                }
                else {
                    MessageBox::Show("Элемент не найден");
                }
                inputBox->Clear();
            }
            else {
                MessageBox::Show("Не верный ввод");
            }
        }

        void OnClearClicked(Object^ sender, EventArgs^ e) {
            delete tree;
            tree = new BinaryTree();
            drawingPanel->Refresh();
        }

        void OnPanelPaint(Object^ sender, PaintEventArgs^ e) {
            DrawTree(e->Graphics, tree->getRoot(),
                drawingPanel->Width / 2, 50, drawingPanel->Width / 4);
        }

    public:
        TreeForm() {
            tree = new BinaryTree();
            InitializeComponent();
        }

        ~TreeForm() {
            delete tree;
        }
    };
}