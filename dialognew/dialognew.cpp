#include "dialognew.h"
#include "ui_dialognew.h"

DialogNew::DialogNew(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogNew)
{
    ui->setupUi(this);
    new_id=-1;

    ui->comboBoxCex->setModel(RelModels::instance()->getModel("bunk_cex"));
    ui->comboBoxCex->setEditable(false);
    colVal curCex;
    curCex.val=1;
    ui->comboBoxCex->setCurrentData(curCex);

    modelRcp = new RestRoTableModel(this);
    modelRcp->setPath("api/elrtr/dosage/recipes");
    ui->tableViewRcp->setModel(modelRcp);

    modelRcpData = new RestRoTableModel(this);
    ui->tableViewCont->setModel(modelRcpData);

    modelDozData = new RestRoTableModel(this);

    ui->dateEdit->setDate(QDate::currentDate());
    ui->timeEdit->setTime(QTime::currentTime());
    ui->lineEditMas->setValidator(new QDoubleValidator(0,1000000,1,this));
    ui->lineEditMas->setText(QString("750"));

    connect(modelRcp,SIGNAL(sigRefresh()),this,SLOT(updFinished()));
    connect(modelDozData,SIGNAL(sigRefresh()),this,SLOT(selectRcpFinished()));
    connect(ui->pushButtonWrite,SIGNAL(clicked(bool)),this,SLOT(writeRcp()));
    connect(ui->pushButtonSelect,SIGNAL(clicked(bool)),this,SLOT(selectRcp()));
    connect(ui->pushButtonEsc,SIGNAL(clicked(bool)),this,SLOT(escRcp()));
    connect(ui->tableViewRcp->selectionModel(),SIGNAL(currentRowChanged(QModelIndex,QModelIndex)),this,SLOT(updRcpData(QModelIndex)));

    getRcp();
}

DialogNew::~DialogNew()
{
    delete ui;
}

int DialogNew::getNewId()
{
    return new_id;
}

void DialogNew::getRcp()
{
    modelRcp->select();
}

void DialogNew::updFinished()
{
    if (modelRcp->rowCount()){
        ui->tableViewRcp->selectRow(0);
    } else {
        modelRcpData->clear();
    }
}


void DialogNew::selectRcp()
{
    int id = modelRcp->getModelData(ui->tableViewRcp->currentIndex().row(),"id").toInt();
    int id_cex = ui->comboBoxCex->getCurrentData().val.toInt();
    QString smas=ui->lineEditMas->text().replace(",",".");
    double mas=smas.toDouble();

    QDateTime dt;
    dt.setDate(ui->dateEdit->date());
    dt.setTime(ui->timeEdit->time());

    QUrlQuery query;
    query.addQueryItem("dtm",dt.toString("yyyy-MM-ddTHH:mm:ss"));

    modelDozData->clear();
    modelDozData->setPath("api/elrtr/dosage/recipes/"+QString::number(id_cex)+"/"+QString::number(id)+"/"+QString::number(mas)+"?"+query.toString());
    modelDozData->select();
    ui->tableViewCont->setModel(modelDozData);
    lock(true);
}

void DialogNew::selectRcpFinished()
{
    if (modelDozData->rowCount()){
        ui->pushButtonWrite->setEnabled(true);
    }
}

void DialogNew::writeRcp()
{
    if (!modelDozData->rowCount()){
        return;
    }

    const int rowRcp = ui->tableViewRcp->currentIndex().row();
    const int id_rcp = modelRcp->getModelData(rowRcp, "id").toInt();
    const int id_cex = ui->comboBoxCex->getCurrentData().val.toInt();

    QString smas = ui->lineEditMas->text().replace(",", ".");
    bool okMas = false;
    const double mas = smas.toDouble(&okMas);
    if (!okMas || mas <= 0) {
        QMessageBox::warning(this, tr("Запись дозировки"),
                             tr("Некорректное значение массы."));
        return;
    }

    QJsonArray items;
    for (int row = 0; row < modelDozData->rowCount(); ++row) {
        const QVariant vMatr = modelDozData->getModelData(row, "id_matr");
        const QVariant vKvo  = modelDozData->getModelData(row, "kvo");
        const QVariant vBunk = modelDozData->getModelData(row, "id_bunk");

        if (vMatr.isNull() || vKvo.isNull() || vBunk.isNull()) {
            QMessageBox::warning(this, tr("Запись дозировки"),
                                 tr("Строка %1 содержит пустые ключевые поля.").arg(row + 1));
            return;
        }

        QJsonObject it;
        it.insert("id_matr", QJsonValue::fromVariant(vMatr));
        it.insert("kvo",     QJsonValue::fromVariant(vKvo));
        it.insert("id_bunk", QJsonValue::fromVariant(vBunk));

        // id_part — основной идентификатор партии; null для fallback
        const QVariant vPart = modelDozData->getModelData(row, "id_part");
        it.insert("id_part", vPart.isNull() ? QJsonValue(QJsonValue::Null)
                                            : QJsonValue::fromVariant(vPart));

        items.append(it);
    }

    QJsonObject root;
    root.insert("items", items);
    const QByteArray body = QJsonDocument(root).toJson(QJsonDocument::Compact);

    QDateTime dt;
    dt.setDate(ui->dateEdit->date());
    dt.setTime(ui->timeEdit->time());

    QUrlQuery query;
    query.addQueryItem("dtm", dt.toString("yyyy-MM-ddTHH:mm:ss"));

    const QString masStr = QString::number(mas, 'g', 15);
    const QString path =
        "api/elrtr/dosage/recipes/" + QString::number(id_cex) +
        "/" + QString::number(id_rcp) +
        "/" + masStr +
        "?" + query.toString(QUrl::FullyEncoded);

    QByteArray data;
    const bool ok = RestConnection::instance()->sendSyncRequest(path, "POST", body, data);
    if (!ok) {
        return;
    }

    QJsonParseError perr;
    const QJsonDocument resp = QJsonDocument::fromJson(data, &perr);
    if (perr.error != QJsonParseError::NoError || !resp.isObject()) {
        RestError::instance()->push(
            tr("Ошибка ответа"),
            tr("Сервер вернул некорректный ответ: ") + perr.errorString());
        return;
    }

    const QJsonObject obj = resp.object();
    if (obj.contains("error")) {
        RestError::instance()->push(
            tr("Ошибка сервера"),
            obj.value("error").toString());
        return;
    }

    const QJsonValue idVal = obj.value("id");
    if (idVal.isUndefined() || idVal.isNull()) {
        RestError::instance()->push(
            tr("Ошибка ответа"),
            tr("Сервер не вернул id новой дозировки."));
        return;
    }

    new_id = idVal.toInt();
    accept();
}

void DialogNew::escRcp()
{
    lock(false);
    ui->tableViewCont->setModel(modelRcpData);
    ui->tableViewCont->resizeToContents();
}

void DialogNew::lock(bool b)
{
    ui->pushButtonWrite->setEnabled(false);
    ui->pushButtonEsc->setEnabled(b);
    ui->pushButtonSelect->setEnabled(!b);
    ui->tableViewRcp->setEnabled(!b);
    ui->lineEditMas->setEnabled(!b);
    ui->dateEdit->setEnabled(!b);
    ui->timeEdit->setEnabled(!b);
    ui->comboBoxCex->setEnabled(!b);
}

void DialogNew::updRcpData(QModelIndex index)
{
    int id = modelRcp->getModelData(index.row(),"id").toInt();
    QString nam = modelRcp->getModelData(index.row(),"nam").toString();
    ui->labelRcp->setText(nam);
    modelRcpData->setPath("api/elrtr/dosage/recipes/"+QString::number(id));
    modelRcpData->select();
}
