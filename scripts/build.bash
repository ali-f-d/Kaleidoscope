clang++ $(llvm-config --cxxflags --ldflags --system-libs --libs core) \
    src/main.cpp -o build/main \
    && echo "Build completed successfully"
