#include "BookDialog.h"

#include <QFormLayout>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>

BookDialog::BookDialog(QWidget *parent)
    : QDialog(parent),
      m_titleEdit(new QLineEdit(this)),
      m_authorEdit(new QLineEdit(this)),
      m_stockSpin(new QSpinBox(this)),
      m_priceSpin(new QDoubleSpinBox(this))
{
    setWindowTitle(tr("Data Buku"));
    setModal(true);

    m_stockSpin->setRange(0, 100000);
    m_stockSpin->setValue(1);

    m_priceSpin->setRange(0.0, 1e9);
    m_priceSpin->setDecimals(0);
    m_priceSpin->setValue(50000);

    QFormLayout *form = new QFormLayout;
    form->addRow(tr("Judul:"),  m_titleEdit);
    form->addRow(tr("Penulis:"), m_authorEdit);
    form->addRow(tr("Stok:"),   m_stockSpin);
    form->addRow(tr("Harga:"),  m_priceSpin);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);

    setLayout(layout);
}

void BookDialog::setData(const QString &title, const QString &author, int stock, double price)
{
    m_titleEdit->setText(title);
    m_authorEdit->setText(author);
    m_stockSpin->setValue(stock);
    m_priceSpin->setValue(price);
}

QString BookDialog::title() const
{
    return m_titleEdit->text();
}

QString BookDialog::author() const
{
    return m_authorEdit->text();
}

int BookDialog::stock() const
{
    return m_stockSpin->value();
}

double BookDialog::price() const
{
    return m_priceSpin->value();
}
