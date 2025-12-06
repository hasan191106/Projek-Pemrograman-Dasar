#include "mainwindow.h"

#include <QTabWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QPushButton>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QDate>
#include <QInputDialog>      // <--- TAMBAH INI

#include "BookDialog.h"
#include "MemberDialog.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      tabs(nullptr),
      bookTable(nullptr),
      memberTable(nullptr),
      rentalTable(nullptr)
{
    setWindowTitle("Rental Buku");
    resize(1200, 680);

    // load data dari file
    system.loadFromFile("data.txt");

    tabs = new QTabWidget(this);
    tabs->addTab(createDashboard(), tr("Dashboard"));
    tabs->addTab(createBooksPage(), tr("Data Buku"));
    tabs->addTab(createMembersPage(), tr("Data Member"));
    tabs->addTab(createRentalsPage(), tr("Transaksi"));

    setCentralWidget(tabs);

    refreshBooksTable();
    refreshMembersTable();
    refreshRentalsTable();
}

MainWindow::~MainWindow()
{
    system.saveToFile("data.txt");
}

// ---------------- DASHBOARD ----------------

QWidget* MainWindow::createDashboard()
{
    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);

    QLabel* title = new QLabel(tr("Dashboard Sistem Rental Buku"));
    title->setObjectName("title");
    title->setAlignment(Qt::AlignCenter);

    QLabel* info = new QLabel(tr(
        "Versi ini menggabungkan:\n"
        "- Backend BookRentalSystem (C++, OOP, file I/O)\n"
        "- Frontend Qt Widgets ala SIMASTER (Dashboard, Data Buku, Member, Transaksi)\n"
        "- Fitur tambah / edit / hapus Buku & Member, serta transaksi peminjaman."
    ));
    info->setAlignment(Qt::AlignCenter);

    layout->addWidget(title);
    layout->addWidget(info);
    layout->addStretch();

    return page;
}

// ---------------- DATA BUKU ----------------

QWidget* MainWindow::createBooksPage()
{
    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);

    QLabel* title = new QLabel(tr("Data Buku"));
    title->setObjectName("subtitle");

    bookTable = new QTableWidget(0, 5, page);
    bookTable->setHorizontalHeaderLabels({"ID","Judul","Penulis","Stok","Harga"});
    bookTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    bookTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    bookTable->setSelectionMode(QAbstractItemView::SingleSelection);
    bookTable->horizontalHeader()->setStretchLastSection(true);

    QPushButton* addBtn    = new QPushButton(tr("Tambah Buku"), page);
    QPushButton* editBtn   = new QPushButton(tr("Edit Buku"), page);
    QPushButton* deleteBtn = new QPushButton(tr("Hapus Buku"), page);

    addBtn->setObjectName("primaryButton");

    connect(addBtn,    &QPushButton::clicked, this, &MainWindow::addBook);
    connect(editBtn,   &QPushButton::clicked, this, &MainWindow::editBook);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::deleteBook);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    btnLayout->addStretch();

    layout->addWidget(title);
    layout->addWidget(bookTable);
    layout->addLayout(btnLayout);

    return page;
}

void MainWindow::refreshBooksTable()
{
    if (!bookTable) return;
    const auto &books = system.getBooks();
    bookTable->setRowCount(static_cast<int>(books.size()));

    for (int i = 0; i < bookTable->rowCount(); ++i) {
        const Book &b = books[static_cast<size_t>(i)];
        bookTable->setItem(i, 0, new QTableWidgetItem(QString::number(b.id)));
        bookTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(b.title)));
        bookTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(b.author)));
        bookTable->setItem(i, 3, new QTableWidgetItem(QString::number(b.stock)));
        bookTable->setItem(i, 4, new QTableWidgetItem(QString("Rp%1").arg(b.price, 0, 'f', 0)));
    }
    bookTable->resizeColumnsToContents();
}

void MainWindow::addBook()
{
    BookDialog dlg(this);
    dlg.setWindowTitle(tr("Tambah Buku"));

    if (dlg.exec() == QDialog::Accepted) {
        if (dlg.title().trimmed().isEmpty()) return;

        system.addBook(dlg.title().trimmed().toStdString(),
                       dlg.author().trimmed().toStdString(),
                       dlg.stock(),
                       dlg.price());
        refreshBooksTable();
    }
}

void MainWindow::editBook()
{
    if (!bookTable) return;
    int row = bookTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Edit Buku"), tr("Pilih salah satu baris buku terlebih dahulu."));
        return;
    }

    bool ok = false;
    int id = bookTable->item(row, 0)->text().toInt(&ok);
    if (!ok) return;

    const auto &books = system.getBooks();
    const Book *selected = nullptr;
    for (const Book &b : books) {
        if (b.id == id) { selected = &b; break; }
    }
    if (!selected) return;

    BookDialog dlg(this);
    dlg.setWindowTitle(tr("Edit Buku"));
    dlg.setData(QString::fromStdString(selected->title),
                QString::fromStdString(selected->author),
                selected->stock,
                selected->price);

    if (dlg.exec() == QDialog::Accepted) {
        system.updateBook(id,
                          dlg.title().trimmed().toStdString(),
                          dlg.author().trimmed().toStdString(),
                          dlg.stock(),
                          dlg.price());
        refreshBooksTable();
        refreshRentalsTable(); // judul bisa berubah di tampilan transaksi
    }
}

void MainWindow::deleteBook()
{
    if (!bookTable) return;
    int row = bookTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Hapus Buku"), tr("Pilih salah satu baris buku terlebih dahulu."));
        return;
    }

    bool ok = false;
    int id = bookTable->item(row, 0)->text().toInt(&ok);
    if (!ok) return;

    auto reply = QMessageBox::question(
        this, tr("Hapus Buku"),
        tr("Yakin ingin menghapus buku ini?\nJika buku sudah pernah dipinjam, penghapusan akan ditolak."),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (!system.deleteBook(id)) {
            QMessageBox::warning(this, tr("Hapus Buku"),
                                 tr("Buku tidak dapat dihapus karena sudah terkait dengan transaksi."));
        }
        refreshBooksTable();
        refreshRentalsTable();
    }
}

// ---------------- DATA MEMBER ----------------

QWidget* MainWindow::createMembersPage()
{
    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);

    QLabel* title = new QLabel(tr("Data Member"));
    title->setObjectName("subtitle");

    memberTable = new QTableWidget(0, 3, page);
    memberTable->setHorizontalHeaderLabels({"ID","Nama","Nomor HP"});
    memberTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    memberTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    memberTable->setSelectionMode(QAbstractItemView::SingleSelection);
    memberTable->horizontalHeader()->setStretchLastSection(true);

    QPushButton* addBtn    = new QPushButton(tr("Tambah Member"), page);
    QPushButton* editBtn   = new QPushButton(tr("Edit Member"), page);
    QPushButton* deleteBtn = new QPushButton(tr("Hapus Member"), page);

    addBtn->setObjectName("primaryButton");

    connect(addBtn,    &QPushButton::clicked, this, &MainWindow::addMember);
    connect(editBtn,   &QPushButton::clicked, this, &MainWindow::editMember);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::deleteMember);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(deleteBtn);
    btnLayout->addStretch();

    layout->addWidget(title);
    layout->addWidget(memberTable);
    layout->addLayout(btnLayout);

    return page;
}

void MainWindow::refreshMembersTable()
{
    if (!memberTable) return;
    const auto &members = system.getMembers();
    memberTable->setRowCount(static_cast<int>(members.size()));

    for (int i = 0; i < memberTable->rowCount(); ++i) {
        const Member &m = members[static_cast<size_t>(i)];
        memberTable->setItem(i, 0, new QTableWidgetItem(QString::number(m.id)));
        memberTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(m.name)));
        memberTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(m.phone)));
    }
    memberTable->resizeColumnsToContents();
}

void MainWindow::addMember()
{
    MemberDialog dlg(this);
    dlg.setWindowTitle(tr("Tambah Member"));

    if (dlg.exec() == QDialog::Accepted) {
        if (dlg.name().trimmed().isEmpty()) return;
        system.addMember(dlg.name().trimmed().toStdString(),
                         dlg.phone().trimmed().toStdString());
        refreshMembersTable();
        refreshRentalsTable();
    }
}

void MainWindow::editMember()
{
    if (!memberTable) return;
    int row = memberTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Edit Member"), tr("Pilih salah satu baris member terlebih dahulu."));
        return;
    }

    bool ok = false;
    int id = memberTable->item(row, 0)->text().toInt(&ok);
    if (!ok) return;

    const auto &members = system.getMembers();
    const Member *selected = nullptr;
    for (const Member &m : members) {
        if (m.id == id) { selected = &m; break; }
    }
    if (!selected) return;

    MemberDialog dlg(this);
    dlg.setWindowTitle(tr("Edit Member"));
    dlg.setData(QString::fromStdString(selected->name),
                QString::fromStdString(selected->phone));

    if (dlg.exec() == QDialog::Accepted) {
        system.updateMember(id,
                            dlg.name().trimmed().toStdString(),
                            dlg.phone().trimmed().toStdString());
        refreshMembersTable();
        refreshRentalsTable(); // nama member bisa berubah
    }
}

void MainWindow::deleteMember()
{
    if (!memberTable) return;
    int row = memberTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Hapus Member"), tr("Pilih salah satu baris member terlebih dahulu."));
        return;
    }

    bool ok = false;
    int id = memberTable->item(row, 0)->text().toInt(&ok);
    if (!ok) return;

    auto reply = QMessageBox::question(
        this, tr("Hapus Member"),
        tr("Yakin ingin menghapus member ini?\n"
           "Jika member sudah memiliki transaksi, penghapusan akan ditolak."),
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (!system.deleteMember(id)) {
            QMessageBox::warning(this, tr("Hapus Member"),
                                 tr("Member tidak dapat dihapus karena sudah terkait dengan transaksi."));
        }
        refreshMembersTable();
        refreshRentalsTable();
    }
}

// ---------------- TRANSAKSI ----------------

QWidget* MainWindow::createRentalsPage()
{
    QWidget* page = new QWidget;
    QVBoxLayout* layout = new QVBoxLayout(page);

    QLabel* title = new QLabel(tr("Transaksi Peminjaman"));
    title->setObjectName("subtitle");

    rentalTable = new QTableWidget(0, 5, page);
    rentalTable->setHorizontalHeaderLabels({"ID","Buku","Member","Tanggal","Status"});
    rentalTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    rentalTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    rentalTable->setSelectionMode(QAbstractItemView::SingleSelection);
    rentalTable->horizontalHeader()->setStretchLastSection(true);

    QPushButton* addBtn = new QPushButton(tr("Peminjaman Baru"), page);
    QPushButton* retBtn = new QPushButton(tr("Tandai Dikembalikan"), page);

    addBtn->setObjectName("primaryButton");

    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addRental);
    connect(retBtn, &QPushButton::clicked, this, &MainWindow::markRentalReturned);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(retBtn);
    btnLayout->addStretch();

    layout->addWidget(title);
    layout->addWidget(rentalTable);
    layout->addLayout(btnLayout);

    return page;
}

void MainWindow::refreshRentalsTable()
{
    if (!rentalTable) return;
    const auto &books   = system.getBooks();
    const auto &members = system.getMembers();
    const auto &rentals = system.getRentals();

    rentalTable->setRowCount(static_cast<int>(rentals.size()));

    auto findBookTitle = [&books](int id)->QString {
        for (const Book &b : books)
            if (b.id == id) return QString::fromStdString(b.title);
        return QStringLiteral("??");
    };
    auto findMemberName = [&members](int id)->QString {
        for (const Member &m : members)
            if (m.id == id) return QString::fromStdString(m.name);
        return QStringLiteral("??");
    };

    for (int i = 0; i < rentalTable->rowCount(); ++i) {
        const Rental &r = rentals[static_cast<size_t>(i)];
        rentalTable->setItem(i, 0, new QTableWidgetItem(QString::number(r.rentalId)));
        rentalTable->setItem(i, 1, new QTableWidgetItem(findBookTitle(r.bookId)));
        rentalTable->setItem(i, 2, new QTableWidgetItem(findMemberName(r.memberId)));
        rentalTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(r.date)));
        rentalTable->setItem(i, 4, new QTableWidgetItem(r.returned ? tr("Dikembalikan") : tr("Dipinjam")));
    }
    rentalTable->resizeColumnsToContents();
}

void MainWindow::addRental()
{
    if (system.getBooks().empty() || system.getMembers().empty()) {
        QMessageBox::warning(this, tr("Peminjaman"),
                             tr("Pastikan sudah ada minimal satu buku dan satu member."));
        return;
    }

    bool ok = false;
    int bookId = QInputDialog::getInt(
        this, tr("Peminjaman Baru"), tr("Masukkan ID Buku:"),
        1, 1, 1000000, 1, &ok
    );
    if (!ok) return;

    int memberId = QInputDialog::getInt(
        this, tr("Peminjaman Baru"), tr("Masukkan ID Member:"),
        1, 1, 1000000, 1, &ok
    );
    if (!ok) return;

    QString today = QDate::currentDate().toString("dd-MM-yyyy");

    Rental r = system.addRental(bookId, memberId, today.toStdString());
    if (r.rentalId == 0) {
        QMessageBox::warning(this, tr("Peminjaman"),
                             tr("Gagal membuat transaksi. Cek ID dan stok buku."));
        return;
    }

    refreshBooksTable();
    refreshRentalsTable();
}

void MainWindow::markRentalReturned()
{
    if (!rentalTable) return;
    int row = rentalTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, tr("Pengembalian"),
                                 tr("Pilih salah satu transaksi terlebih dahulu."));
        return;
    }

    bool ok = false;
    int rentalId = rentalTable->item(row, 0)->text().toInt(&ok);
    if (!ok) return;

    if (!system.markRentalReturned(rentalId)) {
        QMessageBox::information(this, tr("Pengembalian"),
                                 tr("Transaksi tidak ditemukan atau sudah dikembalikan."));
        return;
    }

    refreshBooksTable();
    refreshRentalsTable();
}
