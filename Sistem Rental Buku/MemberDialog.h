#ifndef MEMBERDIALOG_H
#define MEMBERDIALOG_H

#include <QDialog>

class QLineEdit;

class MemberDialog : public QDialog
{
    Q_OBJECT
public:
    explicit MemberDialog(QWidget *parent = nullptr);

    void setData(const QString &name, const QString &phone);

    QString name() const;
    QString phone() const;

private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_phoneEdit;
};

#endif // MEMBERDIALOG_H
