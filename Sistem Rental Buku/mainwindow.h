#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QTabWidget;
class QTableWidget;

#include "BookRentalSystem.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Buku
    void addBook();
    void editBook();
    void deleteBook();

    // Member
    void addMember();
    void editMember();
    void deleteMember();

    // Rental
    void addRental();
    void markRentalReturned();

private:
    QTabWidget   *tabs;
    QTableWidget *bookTable;
    QTableWidget *memberTable;
    QTableWidget *rentalTable;

    BookRentalSystem system;

    QWidget* createDashboard();
    QWidget* createBooksPage();
    QWidget* createMembersPage();
    QWidget* createRentalsPage();

    void refreshBooksTable();
    void refreshMembersTable();
    void refreshRentalsTable();
};

#endif // MAINWINDOW_H
