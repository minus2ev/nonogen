#include "image_processor.h"

#include <QPainter>

#include <string>

ImageProcessor::ImageProcessor(const QString& image_source) {
    m_image.load(image_source);
}

void ImageProcessor::process(int max_dimension, uint8_t threshold) {
    if (m_image.isNull()) {
        m_grid.clear();
        m_col_clues.clear();
        m_row_clues.clear();
        return;
    }
    QImage img = m_image;
    if (img.width() > max_dimension || img.height() > max_dimension) {
        img = img.scaled(max_dimension, max_dimension, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    img = img.convertToFormat(QImage::Format_Grayscale8);
    m_grid.clear();
    m_grid.reserve(img.height());
    for (int y = 0; y < img.height(); ++y) {
        uchar* line = img.scanLine(y);
        std::vector<CellType> row;
        row.reserve(img.width());
        for (int x = 0; x < img.width(); ++x) {
            row.push_back(line[x] < threshold ? CellType::Empty : CellType::Filled);
        }
        m_grid.push_back(row);
    }

    auto calculate_clues = [](int line_count, int line_length, auto cell_at) {
        std::vector<std::vector<int>> result;
        result.reserve(line_count);
        for (int line = 0; line < line_count; ++line) {
            result.emplace_back();
            std::vector<int>& clues = result.back();
            int count = 0;
            for (int position = 0; position < line_length; ++position) {
                if (cell_at(line, position) == CellType::Filled) {
                    count++;
                }
                else if (count > 0) {
                    clues.push_back(count);
                    count = 0;
                }
            }
            if (count > 0) {
                clues.push_back(count);
            }
        }
        return result;
    };

    m_col_clues = calculate_clues(img.width(), img.height(), [this](int x, int y) {
        return m_grid[y][x];
    });
    m_row_clues = calculate_clues(img.height(), img.width(), [this](int y, int x) {
        return m_grid[y][x];
    });
}
