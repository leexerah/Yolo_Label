#ifndef CLASSIFICATION_STORE_H
#define CLASSIFICATION_STORE_H

#include <QMap>
#include <QString>
#include <QStringList>

// Image-level classification labels, stored as one CSV per image folder:
//
//   filename,class_id,class_name
//   img_0001.jpg,0,lumen
//
// Keys are image file names (no directory). class_name is informational;
// class_id is the source of truth when reading.
namespace ClassificationStore
{
    inline constexpr char kFileName[] = "_classification.csv";

    QString csvPathForDir(const QString &imgDir);

    // Parse CSV text into filename -> class_id. Ignores the header row,
    // blank lines, a UTF-8 BOM and rows with a non-numeric/negative class_id.
    QMap<QString, int> parse(const QString &csvText);

    // Format entries as CSV text (with header, without BOM). Rows follow
    // `order` first (file names), then any remaining keys in natural order.
    QString format(const QMap<QString, int> &labels,
                   const QStringList &classNames,
                   const QStringList &order = QStringList());

    QMap<QString, int> load(const QString &csvPath);

    // Writes atomically with a UTF-8 BOM (so Excel shows non-ASCII names).
    // An empty map removes the file. Returns false on write failure.
    bool save(const QString &csvPath,
              const QMap<QString, int> &labels,
              const QStringList &classNames,
              const QStringList &order = QStringList());

    // Reads a class list file: one name per line, blank lines skipped.
    QStringList loadClassNames(const QString &path);
}

#endif // CLASSIFICATION_STORE_H
