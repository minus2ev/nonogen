#pragma once

#include <QImage>
#include <QString>

#include <cstdint>
#include <vector>

#include "common.h"

class ImageProcessor {
public:
    explicit ImageProcessor(const QString& image_source);

    void process(int max_dimension, uint8_t threshold);

    const QImage& image() const { return m_image; }
    std::vector<std::vector<CellType>> grid() const { return m_grid; }
    std::vector<std::vector<int>> col_clues() const { return m_col_clues; }
    std::vector<std::vector<int>> row_clues() const { return m_row_clues; }

private:
    QImage m_image;
    std::vector<std::vector<CellType>> m_grid;
    std::vector<std::vector<int>> m_col_clues;
    std::vector<std::vector<int>> m_row_clues;
};
