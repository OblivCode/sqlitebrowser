#include <QtTest/QTest>

#include "../DbStructureModel.h"
#include "../StructureTableLabel.h"

class TestStructureTableLabel : public QObject
{
    Q_OBJECT

private slots:
    void tableLabels();
};

// Verify that labels track field children without changing stored identifiers or other object types.
void TestStructureTableLabel::tableLabels()
{
    QTreeWidgetItem table;
    table.setText(DbStructureModel::ColumnName, "Employee");
    table.setText(DbStructureModel::ColumnObjectType, "table");
    QCOMPARE(structureTableLabel(table, DbStructureModel::ColumnName, DbStructureModel::ColumnObjectType), QString("Employee (0)"));

    new QTreeWidgetItem(&table);
    new QTreeWidgetItem(&table);
    QCOMPARE(structureTableLabel(table, DbStructureModel::ColumnName, DbStructureModel::ColumnObjectType), QString("Employee (2)"));
    QCOMPARE(table.text(DbStructureModel::ColumnName), QString("Employee"));

    delete table.takeChild(0);
    QCOMPARE(structureTableLabel(table, DbStructureModel::ColumnName, DbStructureModel::ColumnObjectType), QString("Employee (1)"));
    new QTreeWidgetItem(&table);

    // Formatting must not interpret placeholder-like or parenthesized characters in a name.
    table.setText(DbStructureModel::ColumnName, "Sales (West) %2 & Co.");
    QCOMPARE(structureTableLabel(table, DbStructureModel::ColumnName, DbStructureModel::ColumnObjectType), QString("Sales (West) %2 & Co. (2)"));
    QCOMPARE(table.text(DbStructureModel::ColumnName), QString("Sales (West) %2 & Co."));

    table.setText(DbStructureModel::ColumnObjectType, "view");
    QCOMPARE(structureTableLabel(table, DbStructureModel::ColumnName, DbStructureModel::ColumnObjectType), QString("Sales (West) %2 & Co."));

    // Rebuilding a structure node uses the new child count, not a separately cached value.
    QTreeWidgetItem refreshed;
    refreshed.setText(DbStructureModel::ColumnName, "Employee");
    refreshed.setText(DbStructureModel::ColumnObjectType, "table");
    new QTreeWidgetItem(&refreshed);
    QCOMPARE(structureTableLabel(refreshed, DbStructureModel::ColumnName, DbStructureModel::ColumnObjectType), QString("Employee (1)"));
}

QTEST_MAIN(TestStructureTableLabel)
#include "TestStructureTableLabel.moc"
