#ifndef FORMDOZ_H
#define FORMDOZ_H

#include <QWidget>
#include <QAction>
#include <QSettings>
#include "rest/resttablemodel.h"
#include "rest/restrotablemodel.h"
#include "dialognew/dialognew.h"

namespace Ui {
class FormDoz;
}

class ModelDoz : public RestRoTableModel
{
    Q_OBJECT
public:
    explicit ModelDoz(QWidget *parent = nullptr);
    Qt::ItemFlags flags(const QModelIndex &index) const;
    void refresh(QDate beg, QDate end);
    bool setStatus(int row, int status);
    QString getInfo(int row);

protected:
    bool setData(const QModelIndex &index, const QVariant &value, int role);
};

class FormDoz : public QWidget
{
    Q_OBJECT
public:
    explicit FormDoz(QWidget *parent = nullptr);
    ~FormDoz();

private:
    Ui::FormDoz *ui;
    QAction *actionUpd;
    QAction *actionDel;
    QAction *actionConfirm;
    QAction *actionGo;
    QAction *actionNew;
    ModelDoz *modelDoz;
    RestTableModel *modelDozData;
    void loadSettings();
    void saveSettings();
    int current_id;

private slots:
    void setWasteEn(bool b);
    void upd();
    void updFinished();
    void updDozData(QModelIndex index);
    void delDoz();
    void confirmDoz();
    void newDoz();
    void goDoz();
};

#endif // FORMDOZ_H
