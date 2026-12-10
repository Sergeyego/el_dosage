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

    connect(ui->pushButtonUpd,SIGNAL(clicked(bool)),this,SLOT(upd()));
    connect(ui->pushButtonOlap,SIGNAL(clicked(bool)),this,SLOT(showReportOlap()));
    connect(ui->pushButtonTbl,SIGNAL(clicked(bool)),this,SLOT(showReportTbl()));
    connect(modelPart,SIGNAL(sigRefresh()),this,SLOT(calc_sum()));
}

FormRepPack::~FormRepPack()
{
    delete ui;
}

void FormRepPack::upd()
{
    modelPart->setPath("api/elrtr/dosage/report/pack/"+ui->dateEditBeg->date().toString("yyyy-MM-dd")+"/"+ui->dateEditEnd->date().toString("yyyy-MM-dd"));
    modelPart->select();
}

bool FormRepPack::calc_one()
{
    QJsonArray arr;
    bool ok=true;
    bool sel=false;
    for (int i=0; i<ui->tableView->model()->rowCount();i++){
        if (ui->tableView->selectionModel()->isRowSelected(i,QModelIndex())){
            sel=true;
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
    if (!sel){
        QMessageBox::warning(this,tr("Предупреждение"),tr("Ни одной партии не выбрано!"),QMessageBox::Ok);
        ok=sel;
    } else {
        QJsonDocument doc;
        doc.setArray(arr);
        QByteArray data;
        ok=RestConnection::instance()->sendSyncRequest("api/elrtr/dosage/report/pack/","POST",doc.toJson(),data);
        qDebug()<<data;
    }
    return ok;
}

bool FormRepPack::calc_all()
{
    bool ok=true;
    /*QProgressDialog progress;
    progress.setWindowTitle(tr("Формирование отчета"));
    progress.setAutoClose(false);
    progress.setCancelButton(nullptr);
    progress.setMinimumDuration(0);
    progress.setMinimum(0);
    progress.setMaximum(modelPart->rowCount());
    for (int i=0; i<modelPart->rowCount(); i++){
        progress.setValue(i);
        QApplication::processEvents();
        ok = ok && addRasx(i);
        if (!ok){
            break;
        }
    }*/
    return ok;
}

bool FormRepPack::calc()
{
    bool ok=false;
    if (modelPart->rowCount()){
        if (ui->radioButtonAll->isChecked()){
            ok=calc_all();
        } else {
            ok=calc_one();
        }
    }
    return ok;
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
    calc();
    /*if (calc()){
        CubeWidget *w = new CubeWidget(44);
        w->setRange(ui->dateEditBeg->date(),ui->dateEditEnd->date(),true);
        w->setAttribute(Qt::WA_DeleteOnClose);
        w->show();
    }*/
}

void FormRepPack::showReportTbl()
{
    calc();
    /*if (calc()){
        QSqlQuery query;
        query.prepare("select * from rasxod.prep()");
        if (query.exec()){
            QString title=tr("Расход компонентов на упакованные электроды с %1 по %2").arg(ui->dateEditBeg->date().toString("dd.MM.yy")).arg(ui->dateEditEnd->date().toString("dd.MM.yy"));
            FormReport *w = new FormReport(title);
            w->setAttribute(Qt::WA_DeleteOnClose);
            w->show();
        } else {
            QMessageBox::critical(this,tr("Ошибка"),query.lastError().text(),QMessageBox::Ok);
        }
    }*/
}
