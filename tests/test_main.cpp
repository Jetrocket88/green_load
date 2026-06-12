#include <green_load/green_load.h>
#include <cassert>
#include <iostream>

int failures {0};

void check(const bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        failures++;
    } else {
        std::cout << "Passed: " << message << '\n';
    }
}

bool approx_equal(const float a, const float b, const float epsilon = 1e-5f) {
    return std::abs(a - b) < epsilon;
}

/*
void test_triangle_loads_correct_vertex_count() {
    auto mesh = green_load::load_obj("fixtures/triangle.obj");
    check(mesh.vertices.size() == 3, "triangle has 3 vertices");
}
std::cout << std::string(FIXTURES_DIR);
*/


int main() {
    if (failures > 0) {
        std::cerr << "\n" << failures << " test(s) failed\n";
        return 1;
    }
    std::cout << "\nAll tests passed\n";
    return 0;
}
