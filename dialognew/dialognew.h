#ifndef DIALOGNEW_H
#define DIALOGNEW_H

#include <QDialog>
#include <QDomDocument>
#include "rest/restrotablemodel.h"

namespace Ui {
class DialogNew;
}

class DialogNew : public QDialog
{
    Q_OBJECT

public:
    explicit DialogNew(QWidget *parent = nullptr);
    ~DialogNew();
    int getNewId();

private:
    Ui::DialogNew *ui;
    int new_id;
    RestRoTableModel *modelRcp;
    RestRoTableModel *modelRcpData;
    RestRoTableModel *modelDozData;
    void getRcp();

private slots:
    void updFinished();
    void selectRcp();
    void selectRcpFinished();
    void writeRcp();
    void escRcp();
    void lock(bool b);
    void updRcpData(QModelIndex index);
};

#endif // DIALOGNEW_H
