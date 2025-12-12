#pragma once
#include <QMainWindow>
#include <QGraphicsScene>
#include "Tree.h"

namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void on_insertButton_clicked();  
    void on_deleteButton_clicked();

private:
    Ui::MainWindow* ui;
    QGraphicsScene* scene;
    RedBlackTree tree;
    void drawTree();
    void drawNode(RedBlackTree::Node* node, int x, int y, int dx);  
};