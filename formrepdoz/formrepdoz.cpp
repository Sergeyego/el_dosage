#include "formrepdoz.h"
#include "ui_formrepdoz.h"

FormRepDoz::FormRepDoz(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormRepDoz)
{
    ui->setupUi(this);
    ui->dateEditBeg->setDate(QDate::currentDate().addDays(-QDate::currentDate().day()+1));
    ui->dateEditEnd->setDate(QDate::currentDate());
    ui->pushButtonUpd->setIcon(this->style()->standardIcon(QStyle::SP_BrowserReload));
    ui->pushButtonSave->setIcon(this->style()->standardIcon(QStyle::SP_DialogSaveButton));

    modelRep = new RestRoTableModel(this);
    ui->tableView->setModel(modelRep);

    connect(ui->pushButtonUpd,SIGNAL(clicked(bool)),this,SLOT(upd()));
    connect(ui->checkBoxPart,SIGNAL(clicked(bool)),this,SLOT(upd()));
    connect(ui->pushButtonSave,SIGNAL(clicked(bool)),ui->tableView,SLOT(saveXlsx()));
}

FormRepDoz::~FormRepDoz()
{
    delete ui;
}

void FormRepDoz::upd()
{
    QUrlQuery query;
    query.addQueryItem("by_part",ui->checkBoxPart->isChecked() ? "true" : "false");
    modelRep->setPath("api/elrtr/dosage/report/"+ui->dateEditBeg->date().toString("yyyy-MM-dd")+"/"+ui->dateEditEnd->date().toString("yyyy-MM-dd")+"?"+query.toString());
    modelRep->select();
}
