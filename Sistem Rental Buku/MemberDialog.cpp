#include "MemberDialog.h"

#include <QFormLayout>
#include <QLineEdit>
#include <QDialogButtonBox>
#include <QVBoxLayout>

MemberDialog::MemberDialog(QWidget *parent)
    : QDialog(parent),
      m_nameEdit(new QLineEdit(this)),
      m_phoneEdit(new QLineEdit(this))
{
    setWindowTitle(tr("Data Member"));
    setModal(true);

    QFormLayout *form = new QFormLayout;
    form->addRow(tr("Nama:"),      m_nameEdit);
    form->addRow(tr("Nomor HP:"),  m_phoneEdit);

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
    setLayout(layout);
}

void MemberDialog::setData(const QString &name, const QString &phone)
{
    m_nameEdit->setText(name);
    m_phoneEdit->setText(phone);
}

QString MemberDialog::name() const
{
    return m_nameEdit->text();
}

QString MemberDialog::phone() const
{
    return m_phoneEdit->text();
}
