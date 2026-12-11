#ifndef FORMREPPACK_H
#define FORMREPPACK_H

#include <QWidget>
#include <QProgressDialog>
#include "rest/restrotablemodel.h"
#include "formreport/formreport.h"
#include "progressreportdialog/progressreportdialog.h"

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
    ProgressReportDialog *prd;
    QJsonArray selectedPart();

private slots:
    void upd();
    void calc_sum();
    void showReportOlap();
    void showReportTbl();
    void onResult();
};

#endif // FORMREPPACK_H
