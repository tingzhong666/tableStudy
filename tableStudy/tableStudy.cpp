#include "tableStudy.h"
#include <QMessageBox>
#include <QComboBox>

tableStudy::tableStudy(QWidget* parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);

	connect(ui.pushButtonAdd, &QPushButton::clicked, this, &tableStudy::addCicked);
	connect(ui.pushButtonDel, &QPushButton::clicked, this, &tableStudy::delCicked);
	connect(ui.pushButtonShow, &QPushButton::clicked, this, &tableStudy::showClicked);

	m_tableModel = new MyModel(ui.tableView);
	ui.tableView->setModel(m_tableModel);
	ui.tableView->setItemDelegate(new MyDelegate(ui.tableView, m_tableModel));
	//ui.tableView->setEditTriggers(QAbstractItemView::CurrentChanged | QAbstractItemView::SelectedClicked);

	// 某列常保持编辑 仍然还会与model同步数据哦 不要自己手动同步
	connect(m_tableModel, &MyModel::rowsInserted, 
		[&](const QModelIndex& parent, int first, int last) 
		{
			// 闭区间
			for (int i = first; i <= last; i++)
			{
				ui.tableView->openPersistentEditor(m_tableModel->index(i, (int)ColIndex::col2));
			}
		});
}

tableStudy::~tableStudy()
{
}

void tableStudy::addCicked()
{
	m_tableModel->insertRow(m_tableModel->rowCount());
}

void tableStudy::delCicked()
{
	auto index = ui.tableView->currentIndex();
	m_tableModel->removeRow(index.row());
}

void tableStudy::showClicked()
{
	auto index = ui.tableView->currentIndex();
	auto row = index.row();
	auto data1 = m_tableModel->index(row, (int)ColIndex::col1).data(Qt::UserRole);
	auto data2 = m_tableModel->index(row, (int)ColIndex::col2).data(Qt::UserRole);
	QMessageBox::information(this,
		"Info",
		QString("row :%1 col :%2 showText 1: %3 showText 2: %4")
		.arg(index.row())
		.arg(index.column())
		//.arg(data1.toString())
		//.arg(data2.toString())
		.arg(m_tableModel->getData(row, ColIndex::col1))
		.arg(m_tableModel->getData(row, ColIndex::col2))
	);
}

MyModel::MyModel(QObject* parent)
	:QAbstractTableModel(parent)
{
}

int MyModel::rowCount(const QModelIndex& parent) const
{
	return m_units.size();
}

int MyModel::columnCount(const QModelIndex& parent) const
{
	return (int)ColIndex::count;
}

QVariant MyModel::data(const QModelIndex& index, int role) const
{
	auto row = index.row();
	auto col = index.column();
	if (row > m_units.size())  return QVariant();
	if (col > (int)ColIndex::count)  return QVariant();

	switch (role)
	{
	case Qt::DisplayRole:
	case Qt::EditRole:
		switch (ColIndex(col))
		{
		case ColIndex::col1:
			return m_units[row]->col1;
			break;
		case ColIndex::col2:
			return m_units[row]->col2;
			break;
		case ColIndex::count:
		default:
			break;
		}
		break;
	default:
		break;
	}

	return QVariant();
}

bool MyModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
	auto row = index.row();
	auto col = index.column();
	if (row > m_units.size())  return false;
	if (col > (int)ColIndex::count)  return false;

	switch (role)
	{
	case Qt::EditRole:
		switch (ColIndex(col))
		{
		case ColIndex::col1:
			m_units[row]->col1 = value.toString();
			break;
		case ColIndex::col2:
			m_units[row]->col2 = value.toString();
			break;
		case ColIndex::count:
		default:
			return false;
		}
		break;
	default:
		return false;
	}
	return true;
}

bool MyModel::insertRows(int row, int count, const QModelIndex& parent)
{
	if (row > rowCount())  return false;

	// 闭区间
	beginInsertRows(parent, row, row + count - 1);
	for (int i = 0; i < count; i++)
	{
		m_units.insert(m_units.begin() + row, std::make_unique<Unit>());
	}
	endInsertRows();

	return true;
}

bool MyModel::removeRows(int row, int count, const QModelIndex& parent)
{
	if (row >= rowCount())  return false;
	if (row < 0)  return false;

	// 闭区间
	beginRemoveRows(parent, row, row + count - 1);
	for (int i = 0; i < count; i++)
	{
		// 区间 左闭 右开
		m_units.erase(m_units.begin() + row, m_units.begin() + row + count);
	}
	endRemoveRows();

	return true;
}

Qt::ItemFlags MyModel::flags(const QModelIndex& index) const
{
	return QAbstractTableModel::flags(index) | Qt::ItemIsEditable;
}

QVariant MyModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role != Qt::DisplayRole)
	{
		return QAbstractTableModel::headerData(section, orientation, role);
	}
	if (orientation == Qt::Vertical)
	{
		return QAbstractTableModel::headerData(section, orientation, role);
	}
	if (section >= (int)ColIndex::count)
	{
		return QAbstractTableModel::headerData(section, orientation, role);
	}

	return m_head[section];
}

QString MyModel::getData(int row, ColIndex col) const
{
	if (row >= rowCount()) return "";
	if (col == ColIndex::count) return "";

	switch (col)
	{
	case ColIndex::col1:
		return m_units[row]->col1;
	case ColIndex::col2:
		return m_units[row]->col2;
	case ColIndex::count:
	default:
		break;
	}

	return QString();
}

void MyDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
	auto col = index.column();
	if (col >= (int)ColIndex::count)
	{
		QStyledItemDelegate::paint(painter, option, index);
		return;
	}

	if (col == (int)ColIndex::col1)
	{
		auto value = index.data(Qt::DisplayRole).toString();
		if (!value.isEmpty()) value = "前缀" + value;
		painter->save();
		painter->drawText(option.rect, Qt::AlignCenter, value);
		painter->restore();
	}
	if (col == (int)ColIndex::col2)
	{
		QStyledItemDelegate::paint(painter, option, index);
		return;
	}
}

QWidget* MyDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
	auto col = index.column();
	if (col == (int)ColIndex::col2)
	{
		auto combox = new QComboBox(parent);
		combox->addItem("选项1", 11);
		combox->addItem("选项2", 22);
		combox->addItem("选项3", 33);
		combox->setProperty("row", index.row());
		// 触发currentindex变化信号
		// const_cast专门处理const的转换，这里需要传入非const的指针，而当前方法是const的，所以需要转非const
		combox->installEventFilter(const_cast<MyDelegate*>(this));
		return combox;
	}

	return QStyledItemDelegate::createEditor(parent, option, index);
}

void MyDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
	auto col = index.column();
	if (col == (int)ColIndex::col2)
	{
		auto value = index.data().toInt();
		auto combox = qobject_cast<QComboBox*>(editor);
		if (!combox) return;
		auto comboxIndex = combox->findData(value);
		if (comboxIndex >= 0)
		{
			combox->setCurrentIndex(comboxIndex);
			return;
		}
	}
	QStyledItemDelegate::setEditorData(editor, index);
}

void MyDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const
{
	auto col = index.column();
	if (col == (int)ColIndex::col2)
	{
		auto combox = qobject_cast<QComboBox*>(editor);
		if (!combox) return;
		model->setData(index, combox->currentData());
		// 记得return 不然基类方法此方法，会再次调用setdata，传入的value将是下拉框的display文本
		return;
	}
	QStyledItemDelegate::setModelData(editor, model, index);
}

bool MyDelegate::eventFilter(QObject* obj, QEvent* event)
{
	// 下拉框单元格被点击时，设置tableview的当前单元格选中
	if (event->type() == QEvent::MouseButtonPress)
	{
		auto combox = qobject_cast<QComboBox*>(obj);
		if (combox)
		{
			auto row = combox->property("row").toInt();
			auto currentIndex = m_tableView->currentIndex();
			auto objIndex = m_tableModel->index(row, (int)ColIndex::col2);
			m_tableView->setCurrentIndex(objIndex);
		}
	}
	// 如果不调，不会进行后续处理，比如有时候会出现需要连点2次才能展开下拉框的问题
	return QStyledItemDelegate::eventFilter(obj, event);
}
