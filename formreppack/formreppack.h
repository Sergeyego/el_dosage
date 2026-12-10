#ifndef FORMREPPACK_H
#define FORMREPPACK_H

#include <QWidget>
#include <QProgressDialog>
#include "rest/restrotablemodel.h"

namespace Ui {
class FormRepPack;
}

class FormRepPack : public QWidget
{
    Q_OBJECT

public:
    explicit FormRepPack(QWidget *parent = nullptr);
    ~FormRepPack();

private:
    Ui::FormRepPack *ui;
    RestRoTableModel *modelPart;
    bool calc_one();
    bool calc_all();
    bool calc();

private slots:
    void upd();
    void calc_sum();
    void showReportOlap();
    void showReportTbl();
};

#endif // FORMREPPACK_H
