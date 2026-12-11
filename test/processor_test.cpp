#include <catch2/catch_test_macros.hpp>

#include "../src/image_processor.h"

#include <QColor>
#include <QTemporaryDir>

TEST_CASE("ImageProcessor computes a binary grid and nonogram clues") {
    QTemporaryDir directory;
    REQUIRE(directory.isValid());

    QImage source(4, 3, QImage::Format_RGB32);
    source.fill(Qt::white);
    source.setPixelColor(0, 0, Qt::black);
    source.setPixelColor(3, 0, Qt::black);
    source.setPixelColor(1, 1, Qt::black);
    source.setPixelColor(2, 1, Qt::black);
    source.setPixelColor(0, 2, Qt::black);
    source.setPixelColor(1, 2, Qt::black);
    source.setPixelColor(2, 2, Qt::black);

    const QString path = directory.filePath("puzzle.png");
    REQUIRE(source.save(path));

    ImageProcessor processor(path);
    processor.process(4, 128);

    const std::vector<std::vector<CellType>> expected_grid{
        {CellType::Empty, CellType::Filled, CellType::Filled, CellType::Empty},
        {CellType::Filled, CellType::Empty, CellType::Empty, CellType::Filled},
        {CellType::Empty, CellType::Empty, CellType::Empty, CellType::Filled},
    };
    const std::vector<std::vector<int>> expected_column_clues{
        {1}, {1}, {1}, {2}
    };
    const std::vector<std::vector<int>> expected_row_clues{
        {2}, {1, 1}, {1}
    };
    REQUIRE(processor.grid() == expected_grid);
    REQUIRE(processor.col_clues() == expected_column_clues);
    REQUIRE(processor.row_clues() == expected_row_clues);
}

TEST_CASE("ImageProcessor constrains oversized images without distorting the grid") {
    QTemporaryDir directory;
    REQUIRE(directory.isValid());

    QImage source(8, 4, QImage::Format_RGB32);
    source.fill(Qt::white);
    const QString path = directory.filePath("wide.png");
    REQUIRE(source.save(path));

    ImageProcessor processor(path);
    processor.process(4, 128);

    const std::vector<std::vector<int>> expected_column_clues{
        {2}, {2}, {2}, {2}
    };
    const std::vector<std::vector<int>> expected_row_clues{
        {4}, {4}
    };
    REQUIRE(processor.image().size() == QSize(8, 4));
    REQUIRE(processor.grid().size() == 2);
    REQUIRE(processor.grid().front().size() == 4);
    REQUIRE(processor.col_clues() == expected_column_clues);
    REQUIRE(processor.row_clues() == expected_row_clues);
}
