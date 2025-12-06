#ifndef BOOKDIALOG_H
#define BOOKDIALOG_H

#include <QDialog>

class QLineEdit;
class QSpinBox;
class QDoubleSpinBox;

class BookDialog : public QDialog
{
    Q_OBJECT
public:
    explicit BookDialog(QWidget *parent = nullptr);

    void setData(const QString &title, const QString &author, int stock, double price);

    QString title() const;
    QString author() const;
    int     stock() const;
    double  price() const;

private:
    QLineEdit      *m_titleEdit;
    QLineEdit      *m_authorEdit;
    QSpinBox       *m_stockSpin;
    QDoubleSpinBox *m_priceSpin;
};

#endif // BOOKDIALOG_H
