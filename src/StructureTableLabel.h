#ifndef STRUCTURETABLELABEL_H
#define STRUCTURETABLELABEL_H

#include <QTreeWidgetItem>
#include <QCoreApplication>

// Format structure-tree table labels from their existing field children.
// Non-table items retain their original names; identifiers must use the raw item text.
inline QString structureTableLabel(const QTreeWidgetItem& item, int nameColumn, int typeColumn)
{
    const QString name = item.text(nameColumn);
    if(item.text(typeColumn) != "table")
        return name;
    // The identifier itself is never translated; the pattern can be reordered by translators.
    return QCoreApplication::translate("DbStructureModel", "%1 (%2)").arg(name, QString::number(item.childCount()));
}

#endif
