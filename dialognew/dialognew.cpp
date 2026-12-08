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

    //headerDozData<<tr("Шаг")<<tr("Компонент")<<tr("Партия")<<tr("Бункер")<<tr("Кол-во, кг")<<tr("Обший, кг")<<tr("Маломер")<<tr("id_comp")<<tr("id-bunk");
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

    modelDozData->clear();
    modelDozData->setPath("api/elrtr/dosage/recipes/"+QString::number(id_cex)+"/"+QString::number(id)+"/"+QString::number(mas));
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
    modelRcpData->setPath("api/elrtr/dosage/recipes/"+QString::number(id));
    modelRcpData->select();
}
