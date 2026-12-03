#include "classification_store.h"

#include <QCollator>
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QSet>
#include <QStringConverter>
#include <QTextStream>

#include <algorithm>

namespace
{
QStringList splitCsvLine(const QString &line)
{
    QStringList fields;
    QString cur;
    bool inQuotes = false;
    for (int i = 0; i < line.size(); ++i) {
        const QChar ch = line.at(i);
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line.at(i + 1) == '"') { cur += '"'; ++i; }
                else inQuotes = false;
            } else {
                cur += ch;
            }
        } else if (ch == '"') {
            inQuotes = true;
        } else if (ch == ',') {
            fields << cur;
            cur.clear();
        } else {
            cur += ch;
        }
    }
    fields << cur;
    return fields;
}

QString csvField(const QString &s)
{
    if (s.contains(',') || s.contains('"') || s.contains('\n') || s.contains('\r')) {
        QString q = s;
        q.replace("\"", "\"\"");
        return "\"" + q + "\"";
    }
    return s;
}
}

namespace ClassificationStore
{

QString csvPathForDir(const QString &imgDir)
{
    return QDir(imgDir).filePath(QString::fromLatin1(kFileName));
}

QMap<QString, int> parse(const QString &csvText)
{
    QMap<QString, int> out;
    QString text = csvText;
    if (text.startsWith(QChar(0xFEFF))) text.remove(0, 1);

    const QStringList lines = text.split('\n');
    for (QString line : lines) {
        if (line.endsWith('\r')) line.chop(1);
        if (line.trimmed().isEmpty()) continue;
        const QStringList f = splitCsvLine(line);
        if (f.size() < 2) continue;
        bool ok = false;
        const int id = f.at(1).trimmed().toInt(&ok);
        if (!ok || id < 0) continue;          // also skips the header row
        const QString name = f.at(0).trimmed();
        if (name.isEmpty()) continue;
        out.insert(name, id);
    }
    return out;
}

QString format(const QMap<QString, int> &labels,
               const QStringList &classNames,
               const QStringList &order)
{
    QStringList keys;
    QSet<QString> seen;
    for (const QString &k : order) {
        if (labels.contains(k) && !seen.contains(k)) { keys << k; seen.insert(k); }
    }
    QStringList rest;
    for (auto it = labels.constBegin(); it != labels.constEnd(); ++it)
        if (!seen.contains(it.key())) rest << it.key();
    QCollator collator;
    collator.setNumericMode(true);
    std::sort(rest.begin(), rest.end(), collator);
    keys << rest;

    QString out = "filename,class_id,class_name\n";
    for (const QString &k : keys) {
        const int id = labels.value(k);
        const QString name = (id >= 0 && id < classNames.size()) ? classNames.at(id) : QString();
        out += csvField(k) + "," + QString::number(id) + "," + csvField(name) + "\n";
    }
    return out;
}

QMap<QString, int> load(const QString &csvPath)
{
    QFile f(csvPath);
    if (!f.open(QIODevice::ReadOnly)) return {};
    return parse(QString::fromUtf8(f.readAll()));
}

bool save(const QString &csvPath,
          const QMap<QString, int> &labels,
          const QStringList &classNames,
          const QStringList &order)
{
    if (labels.isEmpty()) {
        if (QFile::exists(csvPath)) return QFile::remove(csvPath);
        return true;
    }
    QSaveFile f(csvPath);
    if (!f.open(QIODevice::WriteOnly)) return false;
    QByteArray data("\xEF\xBB\xBF");
    data += format(labels, classNames, order).toUtf8();
    if (f.write(data) != data.size()) { f.cancelWriting(); return false; }
    return f.commit();
}

QStringList loadClassNames(const QString &path)
{
    QStringList names;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return names;
    QString text = QString::fromUtf8(f.readAll());
    if (text.startsWith(QChar(0xFEFF))) text.remove(0, 1);
    for (QString line : text.split('\n')) {
        line = line.trimmed();
        if (!line.isEmpty()) names << line;
    }
    return names;
}

}
