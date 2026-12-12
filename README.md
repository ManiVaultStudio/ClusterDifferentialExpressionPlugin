# ClusterDifferentialExpressionPlugin

ClusterDifferentialExpressionPlugin is a ManiVault plugin for comparing feature expression across selected clusters. It creates per-cluster mean-expression data from the associated point dataset and presents differential-expression summaries in a table.

## How it works

Load at least two cluster datasets associated with point datasets, choose which datasets and clusters to include, and update the table. For each dataset, you can optionally enable an intersection selection using a second cluster dataset. The table compares selected groups by feature and can include additional pre- and post-annotation columns. Selecting a table row maps the selected feature's mean expression back to the relevant points. The table can be exported as CSV.

## Follow the implementation

- [`src/ClusterDifferentialExpressionPlugin.cpp`](src/ClusterDifferentialExpressionPlugin.cpp): streamed point-data reads, per-cluster means, comparisons, table updates, and CSV export.
- [`src/LoadedDatasetsAction.cpp`](src/LoadedDatasetsAction.cpp): loaded dataset, cluster, and intersection-selection controls.
- [`src/SettingsAction.cpp`](src/SettingsAction.cpp): plugin settings and table options.
- [`src/ClusterDifferentialExpressionPlugin.json`](src/ClusterDifferentialExpressionPlugin.json): plugin metadata and declared dependency.
- [`CMakeLists.txt`](CMakeLists.txt): build dependencies and plugin installation.

## Build

Build with CMake 3.22 or newer in a ManiVault development environment with Qt 6 Widgets, WebEngineWidgets, and Test, plus ManiVault Core, PointData, and ClusterData. OpenMP is required; TBB is also required on non-Apple Unix platforms. The target uses C++20.

```powershell
cmake -S . -B build -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault"
cmake --build build --config Release
```

## Build and test

This repository does not currently configure an automated test target.

## License

This project is distributed under the GNU Lesser General Public License, version 3. See [LICENSE](LICENSE).
