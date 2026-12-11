#include "formreppack.h"
#include "ui_formreppack.h"

FormRepPack::FormRepPack(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormRepPack)
{
    ui->setupUi(this);
    ui->dateEditBeg->setDate(QDate::currentDate().addDays(-QDate::currentDate().day()+1));
    ui->dateEditEnd->setDate(QDate::currentDate());
    ui->pushButtonUpd->setIcon(this->style()->standardIcon(QStyle::SP_BrowserReload));

    modelPart = new RestRoTableModel(this);
    ui->tableView->setModel(modelPart);

    prd = new ProgressReportDialog(this);

    connect(ui->pushButtonUpd,SIGNAL(clicked(bool)),this,SLOT(upd()));
    connect(ui->pushButtonOlap,SIGNAL(clicked(bool)),this,SLOT(showReportOlap()));
    connect(ui->pushButtonTbl,SIGNAL(clicked(bool)),this,SLOT(showReportTbl()));
    connect(modelPart,SIGNAL(sigRefresh()),this,SLOT(calc_sum()));
}

FormRepPack::~FormRepPack()
{
    delete ui;
}

QJsonArray FormRepPack::selectedPart()
{
    QJsonArray arr;
    bool selAll=ui->radioButtonAll->isChecked();
    for (int i=0; i<ui->tableView->model()->rowCount();i++){
        if (ui->tableView->selectionModel()->isRowSelected(i,QModelIndex()) || selAll){
            QJsonObject obj;
            obj.insert("id_prt",modelPart->getModelData(i,"id").toInt());
            obj.insert("k_prod",modelPart->getModelData(i,"upack").toDouble());
            obj.insert("k_break",modelPart->getModelData(i,"brk").toDouble());
            obj.insert("k_wast",modelPart->getModelData(i,"loss").toDouble());
            obj.insert("k_garb",modelPart->getModelData(i,"garb").toDouble());
            obj.insert("k_dry",modelPart->getModelData(i,"zames").toDouble());
            arr.append(obj);
        }
    }
    return arr;
}

void FormRepPack::upd()
{
    modelPart->setPath("api/elrtr/dosage/report/pack/"+ui->dateEditBeg->date().toString("yyyy-MM-dd")+"/"+ui->dateEditEnd->date().toString("yyyy-MM-dd"));
    modelPart->select();
}

void FormRepPack::calc_sum()
{
    double sum=0;
    for (int i=0; i<modelPart->rowCount();i++){
        sum+=modelPart->getModelData(i,"upack").toDouble();
    }
    ui->labelSum->setText(tr("Упаковано за период ")+QLocale().toString(sum,'f',1)+tr(" кг"));
}

void FormRepPack::showReportOlap()
{
    /*if (calc()){
        CubeWidget *w = new CubeWidget(44);
        w->setRange(ui->dateEditBeg->date(),ui->dateEditEnd->date(),true);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
    }*/
}

void FormRepPack::showReportTbl()
{
    QJsonArray arr = selectedPart();
    if (arr.isEmpty()){
        QMessageBox::warning(this,tr("Предупреждение"),tr("Ни одной партии не выбрано!"),QMessageBox::Ok);
        return;
    }
    QJsonObject body;
    body.insert("params", arr);
    QJsonDocument doc;
    doc.setObject(body);
    QNetworkReply *reply = RestConnection::instance()->sendRequest(RestConnection::instance()->buildUrl("api/elrtr/dosage/report/all"),"POST",doc.toJson(QJsonDocument::Compact));
    connect(reply,SIGNAL(finished()),this,SLOT(onResult()));
    ui->pushButtonTbl->setEnabled(false);
    prd->show();
}

void FormRepPack::onResult()
{
    ui->pushButtonTbl->setEnabled(true);
    prd->hide();

    QNetworkReply *reply = qobject_cast<QNetworkReply *>(sender());
    if (!reply) {
        return;
    }

    // Извлекаем данные сразу. Нам они понадобятся и для ошибок, и для успешного JSON
    const QByteArray data = reply->readAll();
    const QNetworkReply::NetworkError netError = reply->error();

    // Освобождаем память запроса в цикле событий Qt сразу,
    // чтобы не забыть сделать это в многочисленных return
    reply->deleteLater();

    // Обработка сетевых ошибок (404, 500, таймаут и т.д.)
    if (netError != QNetworkReply::NoError) {
        RestError::instance()->push(tr("Ошибка"), reply->errorString() + "\n" + data);
        return;
    }

    // Парсинг JSON-документа
    QJsonParseError jsonError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &jsonError);

    // Обработка синтаксических ошибок JSON
    if (jsonError.error != QJsonParseError::NoError) {
        QString errorString = tr("Ошибка JSON: ") + jsonError.errorString() +
                              tr("\nПозиция: ") + QString::number(jsonError.offset);
        RestError::instance()->push(tr("Ошибка данных"), errorString);
        return;
    }

    const QJsonObject obj = doc.object();
    if (obj.contains("error")) {
        RestError::instance()->push(tr("Ошибка"),
                                    obj.value("error").toString());
        return;
    }

    QString title=tr("Расход компонентов на упакованные электроды с %1 по %2").arg(ui->dateEditBeg->date().toString("dd.MM.yy")).arg(ui->dateEditEnd->date().toString("dd.MM.yy"));
    FormReport *fr = new FormReport(title);
    fr->setAttribute(Qt::WA_DeleteOnClose);
    fr->setData(obj);
    fr->show();
}
