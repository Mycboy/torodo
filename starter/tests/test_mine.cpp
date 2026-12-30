// YOUR tests. Write at least five real tests here.
//
// Ideas (pick at least five, or add your own):
//   - a header comment that ends exactly where the next token starts
//   - a grain made of two parts joined only at one corner (rule G3)
//   - an L-shaped component: area, centroid, length and width worked out by hand
//   - a blob that touches the border AND is dark: which class wins?
//   - cluster_estimate for a ratio exactly 2.5 (round half away from zero)
//   - summary_line for a tray with no grains at all
//
// For every test, write the expected numbers in a comment and show how you worked them out.
#include "tinytest.hpp"
#include "trayscan/grade.hpp"

using namespace trayscan;

TEST(class_names_are_lower_case) {
    CHECK_EQ(std::string(class_name(GrainClass::Whole)), std::string("whole"));
}

TINYTEST_MAIN
