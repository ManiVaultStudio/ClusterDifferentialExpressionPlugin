#pragma once

#include <PointData/PointData.h>
#include <PointData/storage/interface/PointDataAccess.h>
#include <biovault_bfloat16/biovault_bfloat16.h>

#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <vector>

namespace plugin_point_streaming
{
template<typename Value>
inline float decodeValue(const PointDataAccessView& view, const char* bytes)
{
    if (view.elementSizeBytes != sizeof(Value))
        throw std::runtime_error("Point-data access view has an inconsistent element size");
    Value value;
    std::memcpy(&value, bytes, sizeof(value));
    return static_cast<float>(value);
}

inline float readValue(const PointDataAccessView& view, const std::uint64_t row)
{
    const auto* bytes = view.rowData(row);
    switch (view.elementTypeIndex) {
    case 0: return decodeValue<float>(view, bytes);
    case 1: return decodeValue<biovault::bfloat16_t>(view, bytes);
    case 2: return decodeValue<std::int32_t>(view, bytes);
    case 3: return decodeValue<std::uint32_t>(view, bytes);
    case 4: return decodeValue<std::int16_t>(view, bytes);
    case 5: return decodeValue<std::uint16_t>(view, bytes);
    case 6: return decodeValue<std::int8_t>(view, bytes);
    case 7: return decodeValue<std::uint8_t>(view, bytes);
    default: throw std::invalid_argument("Unsupported point-data element type");
    }
}

template<typename PointDataset>
void copyColumn(const PointDataset& points, std::vector<float>& output, const std::uint64_t dimension)
{
    if (!points.isValid())
        throw std::invalid_argument("Cannot read an invalid point dataset");
    if (dimension >= points->getNumDimensions())
        throw std::out_of_range("Requested point-data dimension is outside the dataset");

    const auto rowCount = static_cast<std::size_t>(points->getNumPoints());
    output.resize(rowCount);
    std::size_t outputRow = 0;
    points->visitColumns(dimension, 1, [&](const PointDataAccessView& view) {
        if (view.columns != 1 || outputRow > rowCount || view.rows > rowCount - outputRow)
            throw std::runtime_error("Point-data column visitor returned an invalid shape");
        for (std::uint64_t row = 0; row < view.rows; ++row)
            output[outputRow++] = readValue(view, row);
    });
    if (outputRow != rowCount)
        throw std::runtime_error("Point-data column visitor returned an unexpected row count");
}

template<typename PointDataset>
void copyColumn(const PointDataset& points, std::vector<float>& output, const std::uint64_t dimension, const std::vector<std::uint64_t>& rowIndices)
{
    if (!points.isValid())
        throw std::invalid_argument("Cannot read an invalid point dataset");
    if (dimension >= points->getNumDimensions())
        throw std::out_of_range("Requested point-data dimension is outside the dataset");

    output.resize(rowIndices.size());
    std::size_t outputRow = 0;
    points->visitColumns(dimension, 1, rowIndices, [&](const PointDataAccessView& view) {
        if (view.columns != 1 || outputRow > rowIndices.size() || view.rows > rowIndices.size() - outputRow)
            throw std::runtime_error("Point-data column visitor returned an invalid shape");
        for (std::uint64_t row = 0; row < view.rows; ++row)
            output[outputRow++] = readValue(view, row);
    });
    if (outputRow != rowIndices.size())
        throw std::runtime_error("Point-data column visitor returned an unexpected row count");
}
} // namespace plugin_point_streaming
