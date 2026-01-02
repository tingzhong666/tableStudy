#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_tableStudy.h"
#include <QStandardItemModel>
#include <QStyledItemDelegate>
#include <QPainter>

class MyModel;
class MyDelegate;
class tableStudy : public QMainWindow
{
    Q_OBJECT

public:
    tableStudy(QWidget *parent = nullptr);
    ~tableStudy();

private:
    void addCicked();
    void delCicked();
    void showClicked();
private:
    Ui::tableStudyClass ui;
    MyModel* m_tableModel;
};

struct Unit;
using UnitPtr = std::unique_ptr<Unit>;
struct Unit
{
    QString col1;
    QString col2;
    //QString id;
    //Unit* parent;
    //QVector<UnitPtr> children;
};

enum class ColIndex : int
{
    col1 = 0,
    col2,
    count
};

class MyModel : public QAbstractTableModel
{
    Q_OBJECT
public:
    explicit MyModel(QObject* parent = nullptr);
public:
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole);
    bool insertRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;
    bool removeRows(int row, int count, const QModelIndex& parent = QModelIndex()) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
        int role = Qt::DisplayRole) const override;

    QString getData(int row, ColIndex col) const;
private:
    //UnitPtr root;
    std::vector<UnitPtr> m_units;
    std::vector<QString> m_head = { "2种状态", "下拉框" };
};

class MyDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit MyDelegate(QTableView* tableView, MyModel* tableModel)
        :QStyledItemDelegate(tableView),
        m_tableView(tableView),
        m_tableModel(tableModel)
    {}
public:
    // painting
    void paint(QPainter* painter,
        const QStyleOptionViewItem& option, const QModelIndex& index) const override;

    // editing
    QWidget* createEditor(QWidget* parent,
        const QStyleOptionViewItem& option,
        const QModelIndex& index) const override;

    void setEditorData(QWidget* editor, const QModelIndex& index) const override;
    void setModelData(QWidget* editor,
        QAbstractItemModel* model,
        const QModelIndex& index) const override;

    bool eventFilter(QObject* obj, QEvent* event) override;
private:
    QTableView* m_tableView;
    MyModel* m_tableModel;
};
