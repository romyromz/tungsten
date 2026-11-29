# Clean 2.2091 UI (Geode Mod Source)

## Option 1: Build Locally with Geode CLI
1. Install Geode v6 and Geode CLI.
2. Extract this zip folder and open a terminal inside it.
3. Run `geode build` to compile `custom.clean-2209-ui.geode` inside the `build/` folder.
4. Open Geometry Dash 2.2091 -> Geode -> Install from File -> select the `.geode` file.

## Option 2: Compile in the Cloud via GitHub Actions (No C++ Setup Needed)
1. Create a new repository on GitHub.
2. Upload the extracted files (`mod.json`, `CMakeLists.txt`, `src/main.cpp`, and `.github/workflows/build.yml`).
3. Open the **Actions** tab on GitHub and wait ~2 minutes for the build to complete.
4. Download the compiled `.geode` file from the **Artifacts** section.
