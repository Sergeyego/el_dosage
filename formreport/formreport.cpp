#include "formreport.h"
#include "ui_formreport.h"

FormReport::FormReport(const QString &title, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormReport)
{
    ui->setupUi(this);
    setWindowTitle(title);

    ui->pushButtonSaveComp->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    ui->pushButtonSaveDiff->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    ui->pushButtonSaveRec->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));

    // --- Модели ---
    modelComp = new RestRoTableModel(this);
    ui->tableViewComp->setModel(modelComp);
    ui->tableViewComp->setSortingEnabled(true);
    ui->tableViewComp->setWindowTitle(title);

    modelDiff = new RestRoTableModel(this);
    ui->tableViewDiff->setModel(modelDiff);
    ui->tableViewDiff->setSortingEnabled(true);
    ui->tableViewDiff->setWindowTitle(
        tr("Сравнение данных опрессовки и упаковки ") + title.right(22));

    modelRec = new RestRoTableModel(this);
    ui->tableViewRec->setModel(modelRec);
    ui->tableViewRec->setSortingEnabled(true);
    ui->tableViewRec->setWindowTitle(tr("Отходы шихты ") + title.right(22));

    // --- Переключатели состава ---
    connect(ui->radioButtonPart,     &QRadioButton::clicked, this, &FormReport::updComp);
    connect(ui->radioButtonMark,     &QRadioButton::clicked, this, &FormReport::updComp);
    connect(ui->radioButtonGroup,    &QRadioButton::clicked, this, &FormReport::updComp);
    connect(ui->radioButtonPartComp, &QRadioButton::clicked, this, &FormReport::updComp);
    connect(ui->radioButtonComp,     &QRadioButton::clicked, this, &FormReport::updComp);
    connect(ui->pushButtonSaveComp,  &QPushButton::clicked,
            ui->tableViewComp, &RestTableView::saveXlsx);

    // --- Переключатели сравнения ---
    connect(ui->radioButtonDiffPart, &QRadioButton::clicked, this, &FormReport::updDiff);
    connect(ui->radioButtonDiffMark, &QRadioButton::clicked, this, &FormReport::updDiff);
    connect(ui->pushButtonSaveDiff,  &QPushButton::clicked,
            ui->tableViewDiff, &RestTableView::saveXlsx);

    // --- Переключатели отходов ---
    connect(ui->radioButtonRecPart,  &QRadioButton::clicked, this, &FormReport::updRec);
    connect(ui->radioButtonRecMark,  &QRadioButton::clicked, this, &FormReport::updRec);
    connect(ui->pushButtonSaveRec,   &QPushButton::clicked,
            ui->tableViewRec, &RestTableView::saveXlsx);
}

FormReport::~FormReport()
{
    delete ui;
}

void FormReport::setData(const QJsonObject &data)
{
    m_cache=data;
    updComp();
    updDiff();
    updRec();
}

// ============================================================
// Определение текущего варианта по радио-кнопкам
// ============================================================
QString FormReport::compVariant() const
{
    if (ui->radioButtonPart->isChecked())     return "part";
    if (ui->radioButtonMark->isChecked())     return "mark";
    if (ui->radioButtonGroup->isChecked())    return "group";
    if (ui->radioButtonPartComp->isChecked()) return "partcomp";
    return "comp";
}

QString FormReport::diffVariant() const
{
    return ui->radioButtonDiffPart->isChecked() ? "part" : "mark";
}

QString FormReport::recVariant() const
{
    return ui->radioButtonRecPart->isChecked() ? "part" : "mark";
}

// ============================================================
// Извлечь вариант из кэша и отдать модели
// ============================================================
void FormReport::applyVariant(const QString &family,
                              const QString &variant,
                              RestRoTableModel *model)
{
    if (m_cache.isEmpty()) {
        model->clear();
        return;
    }
    const QJsonObject fam = m_cache.value(family).toObject();
    const QJsonValue v = fam.value(variant);
    if (v.isObject()) {
        model->setModelData(v.toObject());
    } else {
        model->clear();
    }
}

// ============================================================
// Слоты
// ============================================================
void FormReport::updComp()
{
    applyVariant("pack", compVariant(), modelComp);
    ui->tableViewComp->resizeToContents();
}

void FormReport::updDiff()
{
    applyVariant("diff", diffVariant(), modelDiff);
    ui->tableViewDiff->resizeToContents();
}

void FormReport::updRec()
{
    applyVariant("rec", recVariant(), modelRec);
    ui->tableViewRec->resizeToContents();
}
