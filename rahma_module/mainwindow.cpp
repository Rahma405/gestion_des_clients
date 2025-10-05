#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QPrinter>
#include <QTextDocument>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Connexions des boutons aux fonctions
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::ajouterClient);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::modifierClient);
    connect(ui->pushButton_8, &QPushButton::clicked, this, &MainWindow::supprimerClient);
    connect(ui->pushButton_10, &QPushButton::clicked, this, &MainWindow::trierClients);
    connect(ui->pushButton_9, &QPushButton::clicked, this, &MainWindow::exporterPDF);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Ajouter client
void MainWindow::ajouterClient()
{
    QString id = ui->lineEdit_8->text();
    QString nom = ui->lineEdit->text();
    QString prenom = ui->lineEdit_2->text();
    QString age = ui->lineEdit_6->text();
    QString mail = ui->lineEdit_5->text();
    QString points = ui->lineEdit_7->text();
    QString adresse = ui->lineEdit_4->text();

    if(id.isEmpty() || nom.isEmpty() || prenom.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez remplir l'ID, le nom et le prénom du client !");
        return;
    }

    int row = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(row);
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(id));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(nom));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(prenom));
    ui->tableWidget->setItem(row, 3, new QTableWidgetItem(age));
    ui->tableWidget->setItem(row, 4, new QTableWidgetItem(points));

    // Effacer les champs
    ui->lineEdit_8->clear();
    ui->lineEdit->clear();
    ui->lineEdit_2->clear();
    ui->lineEdit_6->clear();
    ui->lineEdit_5->clear();
    ui->lineEdit_7->clear();
    ui->lineEdit_4->clear();
}

// Modifier client
void MainWindow::modifierClient()
{
    QList<QTableWidgetItem*> selected = ui->tableWidget->selectedItems();
    if(selected.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un client à modifier !");
        return;
    }

    int row = selected.first()->row();

    QString id = ui->lineEdit_8->text();
    QString nom = ui->lineEdit->text();
    QString prenom = ui->lineEdit_2->text();
    QString age = ui->lineEdit_6->text();
    QString points = ui->lineEdit_7->text();

    if(id.isEmpty() || nom.isEmpty() || prenom.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "ID, Nom et Prénom sont obligatoires !");
        return;
    }

    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(id));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(nom));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(prenom));
    ui->tableWidget->setItem(row, 3, new QTableWidgetItem(age));
    ui->tableWidget->setItem(row, 4, new QTableWidgetItem(points));
}

// Supprimer client
void MainWindow::supprimerClient()
{
    QList<QTableWidgetItem*> selected = ui->tableWidget->selectedItems();
    if(selected.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner un client à supprimer !");
        return;
    }

    int row = selected.first()->row();
    ui->tableWidget->removeRow(row);
}

// Trier clients
void MainWindow::trierClients()
{
    int column = ui->comboBox->currentIndex(); // 0=nom, 1=age, 2=points
    bool asc = ui->radioButton->isChecked();   // croissant ou décroissant
    ui->tableWidget->sortItems(column, asc ? Qt::AscendingOrder : Qt::DescendingOrder);
}

// Exporter PDF
void MainWindow::exporterPDF()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter PDF", "", "*.pdf");
    if(fileName.isEmpty()) return;

    QPrinter printer(QPrinter::PrinterResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);

    QString html = "<table border=1><tr>";
    for(int i=0; i<ui->tableWidget->columnCount(); i++) {
        html += "<th>" + ui->tableWidget->horizontalHeaderItem(i)->text() + "</th>";
    }
    html += "</tr>";

    for(int row=0; row<ui->tableWidget->rowCount(); row++) {
        html += "<tr>";
        for(int col=0; col<ui->tableWidget->columnCount(); col++) {
            html += "<td>" + ui->tableWidget->item(row,col)->text() + "</td>";
        }
        html += "</tr>";
    }
    html += "</table>";

    QTextDocument doc;
    doc.setHtml(html);
    doc.print(&printer);

    QMessageBox::information(this, "Succès", "Exportation PDF réussie !");
}
