#ifndef FORMREPORT_H
#define FORMREPORT_H

#include <QWidget>
#include <QJsonObject>
#include "rest/restrotablemodel.h"

namespace Ui { class FormReport; }

class FormReport : public QWidget
{
    Q_OBJECT

public:
    explicit FormReport(const QString &title, QWidget *parent = nullptr);
    ~FormReport();
    void setData(const QJsonObject &data);

private:
    Ui::FormReport *ui;
    QJsonObject m_cache;   // { pack: {...}, rec: {...}, diff: {...} }

    RestRoTableModel *modelComp;
    RestRoTableModel *modelDiff;
    RestRoTableModel *modelRec;

    QString compVariant() const;
    QString diffVariant() const;
    QString recVariant() const;

    void loadAll();
    void applyVariant(const QString &family,
                      const QString &variant,
                      RestRoTableModel *model);

private slots:
    void updComp();
    void updDiff();
    void updRec();
};

#endif // FORMREPORT_H