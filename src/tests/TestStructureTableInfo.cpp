#include <QtTest/QTest>
#include <QStandardItemModel>

#include "../StructureTableInfo.h"

class TestStructureTableInfo : public QObject
{
    Q_OBJECT

private slots:
    void selectionAndReset();
};

// Exercise index normalization, non-table/cleared selections and a rebuilt model.
void TestStructureTableInfo::selectionAndReset()
{
    QStandardItemModel model;
    model.setColumnCount(5);
    QItemSelectionModel selection(&model);
    QString name;
    int columns = -1;

    QVERIFY(!structureTableInfo(&selection, name, columns));
    QVERIFY(!structureTableInfo(nullptr, name, columns));

    auto addTable = [&model](int count) {
        QList<QStandardItem*> row;
        row << new QStandardItem("Employee") << new QStandardItem("table")
            << new QStandardItem << new QStandardItem << new QStandardItem;
        model.appendRow(row);
        for(int i = 0; i < count; ++i)
            row.first()->appendRow(new QStandardItem(QString("field%1").arg(i)));
    };

    addTable(3);
    QModelIndex index = model.index(0, DbStructureModel::ColumnSQL);
    selection.setCurrentIndex(index, QItemSelectionModel::ClearAndSelect);
    QVERIFY(structureTableInfo(&selection, name, columns));
    QCOMPARE(name, QString("Employee"));
    QCOMPARE(columns, 3);

    selection.clearSelection();
    QVERIFY(!structureTableInfo(&selection, name, columns));
    selection.setCurrentIndex(model.index(0, 0, model.index(0, 0)), QItemSelectionModel::ClearAndSelect);
    QVERIFY(!structureTableInfo(&selection, name, columns));

    // A reset invalidates the old selection. The rebuilt tree supplies the new count.
    model.clear();
    QVERIFY(!structureTableInfo(&selection, name, columns));
    model.setColumnCount(5);
    addTable(1);
    selection.setCurrentIndex(model.index(0, 0), QItemSelectionModel::ClearAndSelect);
    QVERIFY(structureTableInfo(&selection, name, columns));
    QCOMPARE(columns, 1);

    model.item(0, DbStructureModel::ColumnObjectType)->setText("view");
    QVERIFY(!structureTableInfo(&selection, name, columns));
}

QTEST_MAIN(TestStructureTableInfo)
#include "TestStructureTableInfo.moc"
