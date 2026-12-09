#include "formdoz.h"
#include "ui_formdoz.h"

FormDoz::FormDoz(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormDoz)
{
    ui->setupUi(this);
    loadSettings();

    current_id=-1;

    ui->dateEditBeg->setDate(QDate::currentDate().addDays(-QDate::currentDate().day()+1));
    ui->dateEditEnd->setDate(QDate::currentDate());

    actionUpd = new QAction(this->style()->standardIcon(QStyle::SP_BrowserReload),tr("Обновить"),this);
    ui->toolButtonUpd->setDefaultAction(actionUpd);

    actionDel = new QAction(this->style()->standardIcon(QStyle::SP_TrashIcon),tr("Удалить"),this);
    ui->toolButtonDelete->setDefaultAction(actionDel);

    actionConfirm = new QAction(this->style()->standardIcon(QStyle::SP_DialogApplyButton),tr("Принять"),this);
    ui->toolButtonConfirm->setDefaultAction(actionConfirm);

    actionNew = new QAction(this->style()->standardIcon(QStyle::SP_FileIcon),tr("Новая"),this);
    ui->toolButtonNew->setDefaultAction(actionNew);

    actionGo = new QAction(this->style()->standardIcon(QStyle::SP_ArrowForward),tr("К дозированию"),this);
    ui->toolButtonGo->setDefaultAction(actionGo);

    modelDoz = new ModelDoz(this);
    ui->tableViewDoz->setModel(modelDoz);

    modelDozData = new RestTableModel("dosage_spnd",this);
    ui->tableViewDozData->setModel(modelDozData);
    setWasteEn(false);

    connect(ui->tableViewDoz->selectionModel(),SIGNAL(currentRowChanged(QModelIndex,QModelIndex)),this,SLOT(updDozData(QModelIndex)));
    connect(modelDoz,SIGNAL(sigRefresh()),this,SLOT(updFinished()));
    connect(ui->checkBoxRcpWaste,SIGNAL(clicked(bool)),this,SLOT(setWasteEn(bool)));

    connect(actionUpd,SIGNAL(triggered(bool)),this,SLOT(upd()));
    connect(actionDel,SIGNAL(triggered(bool)),this,SLOT(delDoz()));
    connect(actionConfirm,SIGNAL(triggered(bool)),this,SLOT(confirmDoz()));
    connect(actionNew,SIGNAL(triggered(bool)),this,SLOT(newDoz()));
    connect(actionGo,SIGNAL(triggered(bool)),this,SLOT(goDoz()));

    upd();
}

FormDoz::~FormDoz()
{
    saveSettings();
    delete ui;
}

void FormDoz::loadSettings()
{
    QSettings settings("szsm", QApplication::applicationName());
    this->ui->splitter->restoreState(settings.value("doz_splitter_width").toByteArray());
}

void FormDoz::saveSettings()
{
    QSettings settings("szsm", QApplication::applicationName());
    settings.setValue("doz_splitter_width",ui->splitter->saveState());
}

void FormDoz::setWasteEn(bool b)
{
    ui->tableViewDozData->setColumnHidden(modelDozData->columnIndex("id_rcp"),!b);
}

void FormDoz::upd()
{
    modelDoz->refresh(ui->dateEditBeg->date(),ui->dateEditEnd->date());
}

void FormDoz::updFinished()
{
    bool ok = modelDoz->rowCount();
    ui->tableViewDozData->setEnabled(ok);
    if (ok){
        int row = current_id>=0 ? modelDoz->findRowByKey(current_id,"id") : -1;
        if (row>=0){
            ui->tableViewDoz->selectRow(row);
        } else {
            ui->tableViewDoz->selectRow(ui->tableViewDoz->model()->rowCount()-1);
        }
    } else {
        modelDozData->setDefaultValue("id_dos",-1);
        modelDozData->clear();
        actionGo->setEnabled(false);
        actionConfirm->setEnabled(false);
        actionDel->setEnabled(false);
    }
}

void FormDoz::updDozData(QModelIndex index)
{
    if (index.row()<0){
        modelDozData->setDefaultValue("id_dos",-1);
        modelDozData->clear();
        actionGo->setEnabled(false);
        actionConfirm->setEnabled(false);
        actionDel->setEnabled(false);
        return;
    }

    int id_doz=modelDoz->getModelData(index.row(),"id").toInt();
    current_id=id_doz;
    modelDozData->setFilter(RestFilter::rule(modelDozData->tableName(),"id_dos",RestFilter::Op::Eq,id_doz));
    modelDozData->setDefaultValue("id_dos",id_doz);
    modelDozData->select();

    int status=modelDoz->getModelData(index.row(),"id_st").toInt();

    actionGo->setEnabled(status==0);
    actionConfirm->setEnabled(status!=1);
    actionDel->setEnabled(true);
}

void FormDoz::delDoz()
{
    int row = ui->tableViewDoz->currentIndex().row();
    if (row<0){
        return;
    }

    int id=modelDoz->getModelData(row ,"id").toInt();
    if (QMessageBox::question(this, tr("Удаление"),
                            tr("Удалить дозировку %1?").arg(modelDoz->getInfo(row)),
                            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    QByteArray data;
    const QString path = "api/elrtr/dosage/delete/" + QString::number(id);
    if (RestConnection::instance()->sendSyncRequest(path, "DELETE", QByteArray(), data)) {
        modelDoz->removeRow(row);
    }
}

void FormDoz::confirmDoz()
{
    int row=ui->tableViewDoz->currentIndex().row();
    if (row<0){
        return;
    }

    if (QMessageBox::question(this, tr("Принять дозировку"),
                              tr("Принять дозировку %1 вручную?").arg(modelDoz->getInfo(row)),
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    modelDoz->setStatus(row,1);
    upd();
}

void FormDoz::newDoz()
{
    DialogNew d;
    if (d.exec()==QDialog::Accepted){
        current_id=d.getNewId();
        upd();
    }
}

void FormDoz::goDoz()
{
    int row=ui->tableViewDoz->currentIndex().row();
    if (row<0){
        return;
    }
    modelDoz->setStatus(row,2);
    upd();
}

ModelDoz::ModelDoz(QWidget *parent) : RestRoTableModel(parent)
{

}

Qt::ItemFlags ModelDoz::flags(const QModelIndex &index) const
{
    if (index.column()==columnIndex("parti")){
        return Qt::ItemIsEditable | Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    }
    return RestRoTableModel::flags(index);
}

void ModelDoz::refresh(QDate beg, QDate end)
{
    this->setPath("api/elrtr/dosage/list/"+beg.toString("yyyy-MM-dd")+"/"+end.toString("yyyy-MM-dd"));
    select();
}

bool ModelDoz::setStatus(int row, int status)
{
    if (row<0 || row>=rowCount()){
        return false;
    }
    int iddos = getModelData(row,"id").toInt();
    QByteArray body, data;
    body = QStringLiteral("<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
                        "<root><result>%1</result></root>")
            .arg(status).toUtf8();
    bool ok = RestConnection::instance()->sendSyncRequest("api/elrtr/dosage/result/" + QString::number(iddos),"POST",body,data,"application/xml");
    return ok;
}

QString ModelDoz::getInfo(int row)
{
    if (row<0 || row>=rowCount()){
        return QString();
    }
    QString info;
    info += "id="+getModelData(row,"id").toString()+";";
    info += " "+getModelData(row,"rcp").toString()+";";
    info += +" "+tr("от")+" "+getModelData(row,"dat").toDate().toString("dd.MM.yyyy")+" "+getModelData(row,"tm").toTime().toString("HH:mm")+";";
    info += " "+getModelData(row,"kvo").toString()+" "+tr("кг");
    return info;
}

bool ModelDoz::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (index.column() == this->columnIndex("parti")){
        QByteArray data;
        QJsonDocument doc;
        QJsonObject object
            {
                {"parti", value.toString()}
            };
        doc.setObject(object);
        QByteArray body=doc.toJson();
        int id = this->getModelData(index.row(),"id").toInt();
        bool ok = RestConnection::instance()->sendSyncRequest("api/elrtr/dosage/patch/"+QString::number(id),"PATCH",body,data);
        if (!ok){
            return false;
        }
    }
    return RestRoTableModel::setData(index,value,role);
}
