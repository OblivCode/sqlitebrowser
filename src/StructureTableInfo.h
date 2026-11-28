#ifndef STRUCTURETABLEINFO_H
#define STRUCTURETABLEINFO_H

#include "DbStructureModel.h"

#include <QItemSelectionModel>

// Read the selected structure-tree table's existing field nodes without querying the database.
// The caller must pass the structure branch's selection model; browsable table nodes have no children.
// Outputs are only changed when a selected table is found.
inline bool structureTableInfo(const QItemSelectionModel* selection, QString& name, int& columns)
{
    if(!selection)
        return false;

    const QModelIndex current = selection->currentIndex();
    // A current index can survive a cleared selection, so validity alone is not enough.
    if(!current.isValid() || !selection->isSelected(current))
        return false;

    // Only the name-column index has children in DbStructureModel; other columns report zero rows.
    const QModelIndex table = current.sibling(current.row(), DbStructureModel::ColumnName);
    const QModelIndex type = current.sibling(current.row(), DbStructureModel::ColumnObjectType);
    const QAbstractItemModel* model = current.model();
    if(!table.isValid() || model->data(type, Qt::EditRole).toString() != "table")
        return false;

    name = model->data(table, Qt::EditRole).toString();
    columns = model->rowCount(table);
    return true;
}

#endif
