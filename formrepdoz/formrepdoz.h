#ifndef FORMREPDOZ_H
#define FORMREPDOZ_H

#include <QWidget>
#include "rest/restrotablemodel.h"


namespace Ui {
class FormRepDoz;
}

class FormRepDoz : public QWidget
{
    Q_OBJECT

public:
    explicit FormRepDoz(QWidget *parent = nullptr);
    ~FormRepDoz();

private:
    Ui::FormRepDoz *ui;
    RestRoTableModel *modelRep;

private slots:
    void upd();
};

#endif // FORMREPDOZ_H
