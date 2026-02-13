#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <memory>
#include <QGraphicsItem>
#include <QBrush>
#include <QPen>

#include "TreeModel.h"
#include "MyTable.h"
#include "Node.h"

#include "CustomItem.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->treeView->setModel(new MyTree(std::make_unique<TreeModel::Node>(nullptr, "root node"), this));
    ui->treeView->model()->insertRow(0, {});

    ui->tableView->setModel(new MyTable(this));

    auto scene = new QGraphicsScene(this);

    auto customItem = new CustomItem();
    // Линия
    scene->addItem(customItem);
    customItem->setPos(50,50);

    auto elipse = scene->addEllipse(25,25, 15, 15);
    elipse->setFlag(QGraphicsItem::ItemIsSelectable);
    elipse->setFlag(QGraphicsItem::ItemIsMovable);

    ui->graphicsView->setScene(scene);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
}


void MainWindow::on_pushButton_2_clicked()
{
    ui->treeView->reset();
}

