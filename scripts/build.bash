clang++ -g -o3 $(llvm-config --cxxflags) \
    src/main.cpp -o build/main \
    $(llvm-config --ldflags --system-libs --libs core) \
    && echo "Build completed successfully"
