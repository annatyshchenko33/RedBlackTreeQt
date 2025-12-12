#include "MainWindow.h"
#include "ui_mainwindow.h" 
#include <QGraphicsEllipseItem>
#include <QGraphicsTextItem>
#include <QMessageBox>
#include <QGraphicsLineItem>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), scene(new QGraphicsScene(this)) 
{
    ui->setupUi(this);

    ui->treeGraphicsView->setScene(scene);
    ui->treeGraphicsView->setRenderHint(QPainter::Antialiasing);

    connect(ui->insertButton, &QPushButton::toggled, this, &MainWindow::on_insertButton_clicked);
    connect(ui->deleteButton, &QPushButton::toggled, this, &MainWindow::on_deleteButton_clicked);

}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::drawTree() {
    scene->clear();
    if (tree.getRoot() != tree.getNil()) {
        drawNode(tree.getRoot(), 400, 20, 200); 
    }
}

void MainWindow::drawNode(RedBlackTree::Node* node, int x, int y, int dx) {
    if (node == tree.getNil()) return;

    QGraphicsEllipseItem* ellipse = scene->addEllipse(x, y, 30, 30,
        QPen(Qt::black),
        node->color ? QBrush(Qt::red) : QBrush(Qt::black));

    QGraphicsTextItem* text = scene->addText(QString::number(node->key));
    text->setDefaultTextColor(Qt::white);
    text->setPos(x + 5, y + 2);


    if (node->left != tree.getNil()) {
        scene->addLine(x + 15, y + 30, x - dx + 15, y + 60, QPen(Qt::black));
        drawNode(node->left, x - dx, y + 60, dx / 2);
    }

 
    if (node->right != tree.getNil()) {
        scene->addLine(x + 15, y + 30, x + dx + 15, y + 60, QPen(Qt::black));
        drawNode(node->right, x + dx, y + 60, dx / 2);
    }
}


void MainWindow::on_insertButton_clicked() {
    bool ok;
    int key = ui->inputLine->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Error", "Invalid number");
        return;
    }
    tree.insert(key);
    drawTree();
    ui->inputLine->clear();
}


void MainWindow::on_deleteButton_clicked() {
    bool ok;
    int key = ui->inputLine->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Error", "Invalid number");
        return;
    }
    tree.remove(key);
    drawTree();
    ui->inputLine->clear();
}