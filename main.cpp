#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QRandomGenerator>
#include <QDateTime>
#include <iostream>

#define MAX_DOUBLE_RANGE 1000.0
#define MIN_DOUBLE_RANGE 0.0

#define MIN_COL_COUNT 5
#define MAX_COL_COUNT 20
#define NUM_ROW_COUNT 1000000




// STRING VALUES (Used in data cells)
QString getRandomColor() {
    static const QStringList colors = {"Red", "Orange", "Yellow", "Green", "Blue", "Indigo", "Violet"};
    int index = QRandomGenerator::global()->bounded(colors.size());
    return colors[index];
}



// Generate a random double between min and max
double getRandomDouble(double min = MIN_DOUBLE_RANGE, double max = MAX_DOUBLE_RANGE) {
    return QRandomGenerator::global()->generateDouble() * (max - min) + min;
}


// Generate a random binary value (0 or 1)
int getRandomBinary() {
    return QRandomGenerator::global()->bounded(2);
}

// Generate random column names
QString generateColumnName(int index) {
    return QString("Column_%1").arg(index + 1);
}

int main(int argc, char *argv[]) {
    QCoreApplication a(argc, argv);

    const int numRows = ROW_COUNT;
    const int minCols = MIN_COL_COUNT;
    const int maxCols = MAX_COL_COUNT;

    int totalCols = QRandomGenerator::global()->bounded(minCols, maxCols + 1);
    int binaryCols = static_cast<int>(totalCols * 0.6);
    int colorCols = 1;
    int doubleCols = totalCols - binaryCols - colorCols;

    std::cout << "Generating CSV with:\n"
              << totalCols << " total columns\n"
              << binaryCols << " binary columns\n"
              << colorCols << " color column\n"
              << doubleCols << " double columns\n";

    QFile file("C:/Users/Andrew.Wallo1/Documents/misc/test_folders_csv2xlsx/myCSVstuff/big_test.csv");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        std::cerr << "Could not open file for writing.\n";
        return -1;
    }

    QTextStream out(&file);

    // Generate headers
    QStringList headers;
    for (int i = 0; i < binaryCols; ++i)
        headers << "Binary_" + QString::number(i + 1);
    headers << "Color";
    for (int i = 0; i < doubleCols; ++i)
        headers << "Double_" + QString::number(i + 1);

    out << headers.join(",") << "\n";

    // Generate rows
    for (int row = 0; row < numRows; ++row) {
        QStringList rowData;

        // Binary values
        for (int i = 0; i < binaryCols; ++i)
            rowData << QString::number(getRandomBinary());

        // Rainbow color
        rowData << getRandomColor();

        // Double values
        for (int i = 0; i < doubleCols; ++i)
            rowData << QString::number(getRandomDouble(), 'f', 4); // 4 decimal places

        out << rowData.join(",") << "\n";

        // Optional: progress log
        if (row % 100000 == 0)
            std::cout << "Generated " << row << " rows...\n";
    }

    file.close();
    std::cout << "CSV generation complete: big_test.csv\n";

    return 0;
}
