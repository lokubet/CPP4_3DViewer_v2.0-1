#include <random>

#include "gtest/gtest.h"
#include "s21_matrix.h"

::testing::AssertionResult compareMatrixByElement(
    my_matrix::S21Matrix const &matrix1, my_matrix::S21Matrix const &matrix2) {
  if (matrix1.getRows() != matrix2.getRows() ||
      matrix1.getCols() != matrix2.getCols())
    return ::testing::AssertionFailure();

  const double EPS = matrix1.getEps();
  for (int i = 0, i_max = matrix1.getRows(); i < i_max; ++i)
    for (int j = 0, j_max = matrix1.getCols(); j < j_max; ++j)
      EXPECT_NEAR(matrix1(i, j), matrix2(i, j), EPS);
  return ::testing::AssertionSuccess();
}

template <int rows, int cols>
::testing::AssertionResult compareMatrixByElement(
    my_matrix::S21Matrix const &matrix1, double const (&matrix2)[rows][cols]) {
  if (matrix1.getRows() != rows || matrix1.getCols() != cols)
    return ::testing::AssertionFailure();

  const double EPS = matrix1.getEps();
  for (int i = 0, i_max = matrix1.getRows(); i < i_max; ++i)
    for (int j = 0, j_max = matrix1.getCols(); j < j_max; ++j)
      EXPECT_NEAR(matrix1(i, j), matrix2[i][j], EPS);
  return ::testing::AssertionSuccess();
};

TEST(MatrixDefoultConstructTest, test1) {
  using namespace my_matrix;
  S21Matrix prompt;
  EXPECT_EQ(prompt.empty(), true);
  EXPECT_EQ(prompt.getRows(), 0);
  EXPECT_EQ(prompt.getCols(), 0);
}

TEST(MatrixTwoIntConstructTest, test2) {
  using namespace my_matrix;
  constexpr int rows = 10;
  constexpr int cols = 10;
  S21Matrix prompt(rows, cols);
  double prompt1[rows][cols] = {};

  compareMatrixByElement<rows, cols>(prompt, prompt1);
}

TEST(MatrixTwoIntConstructTest, test3) {
  using namespace my_matrix;
  constexpr int rows = 3;
  constexpr int cols = 4;
  S21Matrix prompt(rows, cols);
  double prompt1[rows][cols] = {};

  compareMatrixByElement<rows, cols>(prompt, prompt1);
}

TEST(MatrixTwoIntConstructTest, test4) {
  using namespace my_matrix;
  constexpr int rows = 1;
  constexpr int cols = 4;
  S21Matrix prompt(rows, cols);
  double prompt1[rows][cols] = {};

  compareMatrixByElement<rows, cols>(prompt, prompt1);
}

TEST(MatrixTwoIntConstructTest, test5) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 1;
  S21Matrix prompt(rows, cols);
  double prompt1[rows][cols] = {};

  compareMatrixByElement<rows, cols>(prompt, prompt1);
}

TEST(MatrixTwoIntConstructTest, test6) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 0;
  S21Matrix prompt(rows, cols);

  EXPECT_EQ(prompt.empty(), true);
  EXPECT_EQ(prompt.getRows(), rows);
  EXPECT_EQ(prompt.getCols(), cols);
}

TEST(MatrixTwoIntConstructTest, test7) {
  using namespace my_matrix;
  constexpr int rows = 0;
  constexpr int cols = 0;
  S21Matrix prompt(rows, cols);

  EXPECT_EQ(prompt.empty(), true);
  EXPECT_EQ(prompt.getRows(), rows);
  EXPECT_EQ(prompt.getCols(), cols);
}

TEST(MatrixTwoIntConstructTest, test8) {
  using namespace my_matrix;
  constexpr int rows = -1;
  constexpr int cols = 0;
  ASSERT_THROW(S21Matrix prompt(rows, cols), std::length_error);
}

TEST(MatrixTwoIntConstructTest, test9) {
  using namespace my_matrix;
  constexpr int rows = -1;
  constexpr int cols = -1;
  ASSERT_THROW(S21Matrix prompt(rows, cols), std::length_error);
}

TEST(MatrixSetElemTest, test10) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 1;
  S21Matrix prompt(rows, cols);
  constexpr int i = 2;
  constexpr int j = 0;
  constexpr double value = 5;
  ASSERT_NO_THROW(prompt(i, j) = value);
  double prompt1[rows][cols] = {};
  prompt1[i][j] = value;

  compareMatrixByElement<rows, cols>(prompt, prompt1);
}

TEST(MatrixSetElemTest, test11) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;
  S21Matrix prompt(rows, cols);
  constexpr int i = 3;
  constexpr int j = 2;
  constexpr double value = 0.001;
  ASSERT_NO_THROW(prompt(i, j) = value);
  double prompt1[rows][cols] = {};
  prompt1[i][j] = value;

  compareMatrixByElement<rows, cols>(prompt, prompt1);
}

TEST(MatrixSetElemTest, test12) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;
  S21Matrix prompt(rows, cols);
  constexpr int i = -3;
  constexpr int j = 2;
  constexpr double value = 0.001;

  ASSERT_THROW(prompt(i, j) = value, std::out_of_range);
}

TEST(MatrixSetElemTest, test13) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;
  const S21Matrix prompt(rows, cols);
  constexpr int i = 3;
  constexpr int j = 2;
  ASSERT_NO_THROW(prompt(i, j));
}

TEST(MatrixSetElemTest, test14) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;
  const S21Matrix prompt(rows, cols);
  constexpr int i = -3;
  constexpr int j = 2;
  ASSERT_THROW(prompt(i, j), std::out_of_range);
}

TEST(MatrixCopyContructTest, test15) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;

  S21Matrix prompt(rows, cols);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows; ++i)
    for (int j = 0; j < cols; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(prompt);
  compareMatrixByElement(prompt, prompt1);
}

TEST(MatrixCopyContructTest, test16) {
  using namespace my_matrix;
  constexpr int rows = 0;
  constexpr int cols = 3;

  S21Matrix prompt(rows, cols);

  S21Matrix prompt1(prompt);
  compareMatrixByElement(prompt, prompt1);
}

TEST(MatrixCopyContructTest, test17) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;

  S21Matrix prompt(rows, cols);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows; ++i)
    for (int j = 0; j < cols; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(prompt);

  S21Matrix prompt2(std::move(prompt1));
  compareMatrixByElement(prompt2, prompt);
  EXPECT_TRUE(prompt1.empty());
  EXPECT_EQ(prompt1.getRows(), 0);
  EXPECT_EQ(prompt1.getCols(), 0);
}

TEST(MatrixCopyOperationTest, test18) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;

  S21Matrix prompt(rows, cols);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows; ++i)
    for (int j = 0; j < cols; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1 = prompt;

  compareMatrixByElement(prompt1, prompt);
}

TEST(MatrixCopyOperationTest, test19) {
  using namespace my_matrix;
  constexpr int rows = 4;
  constexpr int cols = 3;

  S21Matrix prompt(rows, cols);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows; ++i)
    for (int j = 0; j < cols; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(prompt);

  S21Matrix prompt2 = std::move(prompt1);
  compareMatrixByElement(prompt2, prompt);
  EXPECT_TRUE(prompt1.empty());
  EXPECT_EQ(prompt1.getRows(), 0);
  EXPECT_EQ(prompt1.getCols(), 0);
}

TEST(MatrixEqMatrixTest, test20) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1 = prompt;

  EXPECT_EQ(prompt1.EqMatrix(prompt), SUCCESS);
}

TEST(MatrixEqMatrixTest, test21) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1;

  EXPECT_EQ(prompt1.EqMatrix(prompt), FAILURE);
}

TEST(MatrixEqMatrixTest, test22) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  EXPECT_EQ(prompt1.EqMatrix(prompt), FAILURE);
}

TEST(MatrixEqMatrixTest, test23) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  constexpr int rows1 = 3;
  constexpr int cols1 = 4;

  S21Matrix prompt1(rows1, cols1);

  EXPECT_EQ(prompt1.EqMatrix(prompt), FAILURE);
}

TEST(MatrixSumMatrixTest, test24) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j)
      prompt_total(i, j) = prompt(i, j) + prompt1(i, j);

  ASSERT_NO_THROW(prompt.SumMatrix(prompt1));
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixSumMatrixTest, test25) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;
  constexpr int rows1 = 3;
  constexpr int cols1 = 4;

  S21Matrix prompt(rows0, cols0);

  S21Matrix prompt1(rows1, cols1);

  ASSERT_THROW(prompt.SumMatrix(prompt1), std::logic_error);
}

TEST(MatrixSubMatrixTest, test26) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j)
      prompt_total(i, j) = prompt(i, j) - prompt1(i, j);

  ASSERT_NO_THROW(prompt.SubMatrix(prompt1));
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixSubMatrixTest, test27) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;
  constexpr int rows1 = 3;
  constexpr int cols1 = 4;

  S21Matrix prompt(rows0, cols0);

  S21Matrix prompt1(rows1, cols1);

  ASSERT_THROW(prompt.SubMatrix(prompt1), std::logic_error);
}

TEST(MatrixMulNumberTest, test28) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  constexpr double mul_num = 0.333;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt_total(i, j) = prompt(i, j) * mul_num;

  ASSERT_NO_THROW(prompt.MulNumber(mul_num));
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixMulMatrixTest, test29) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(cols0, rows0);

  for (int i = 0; i < cols0; ++i)
    for (int j = 0; j < rows0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, rows0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < rows0; ++j)
      for (int k = 0; k < cols0; ++k)
        prompt_total(i, j) += prompt(i, k) * prompt1(k, j);

  ASSERT_NO_THROW(prompt.MulMatrix(prompt1));

  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixMulMatrixTest, test30) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;
  constexpr int rows1 = 5;
  constexpr int cols1 = 4;

  S21Matrix prompt(rows0, cols0);

  S21Matrix prompt1(rows1, cols1);

  ASSERT_THROW(prompt.MulMatrix(prompt1), std::logic_error);
}

TEST(MatrixMulMatrixTest, test31) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 0;

  S21Matrix prompt(rows0, cols0);

  S21Matrix prompt1(cols0, rows0);

  S21Matrix prompt_total(rows0, rows0);

  ASSERT_NO_THROW(prompt.MulMatrix(prompt1));

  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixTransposeTest, test32) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt0(rows0, cols0);
  S21Matrix prompt1(cols0, rows0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i) {
    for (int j = 0; j < cols0; ++j) {
      prompt0(i, j) = distr(gen);
      prompt1(j, i) = prompt0(i, j);
    }
  }

  ASSERT_NO_THROW(prompt0 = prompt0.Transpose());

  compareMatrixByElement(prompt0, prompt1);
}

TEST(MatrixDeterminantTest, test33) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt0(rows0, cols0);

  ASSERT_THROW(prompt0.Determinant(), std::logic_error);
}

TEST(MatrixDeterminantTest, test34) {
  using namespace my_matrix;
  constexpr int rows0 = 0;
  constexpr int cols0 = 0;

  S21Matrix prompt0(rows0, cols0);
  double det = 0;

  ASSERT_NO_THROW(det = prompt0.Determinant());

  EXPECT_EQ(det, 1);
}

TEST(MatrixDeterminantTest, test35) {
  using namespace my_matrix;
  constexpr int rows0 = 2;
  constexpr int cols0 = 2;

  S21Matrix prompt0(rows0, cols0);
  prompt0(0, 0) = 3;
  prompt0(0, 1) = 8;
  prompt0(1, 0) = 4;
  prompt0(1, 1) = 6;

  double det = 0;

  ASSERT_NO_THROW(det = prompt0.Determinant());

  EXPECT_EQ(det, -14);
}

TEST(MatrixDeterminantTest, test36) {
  using namespace my_matrix;
  constexpr int rows0 = 5;
  constexpr int cols0 = 5;

  S21Matrix prompt0(rows0, cols0);
  prompt0(0, 0) = 1;
  prompt0(1, 1) = 5;
  prompt0(1, 2) = 7;
  prompt0(2, 1) = 6;
  prompt0(2, 2) = 12;
  prompt0(3, 3) = -3;
  prompt0(4, 4) = -2;

  double det = 0;

  ASSERT_NO_THROW(det = prompt0.Determinant());

  EXPECT_EQ(det, 108);
}

TEST(MatrixDeterminantTest, test37) {
  using namespace my_matrix;
  constexpr int rows0 = 1;
  constexpr int cols0 = 1;

  S21Matrix prompt0(rows0, cols0);
  prompt0(0, 0) = 5;

  double det = 0;

  ASSERT_NO_THROW(det = prompt0.Determinant());

  EXPECT_EQ(det, 5);
}

TEST(MatrixCalcComplementsTest, test38) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 4;
  constexpr double prompt_num[][4] = {
      {0, 1, 2, 3}, {1, 4, 10, 20}, {2, 5, 9, 12}, {3, 10, 14, 16}};
  constexpr double prompt_key[][4] = {{-96, -36, 76, -26},
                                      {4, 11, -19, 9},
                                      {20, -40, 38, -12},
                                      {-2, 23, -19, 5}};

  S21Matrix prompt0(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt0(i, j) = prompt_num[i][j];

  S21Matrix prompt1(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = prompt_key[i][j];

  S21Matrix result;

  ASSERT_NO_THROW(result = prompt0.CalcComplements());

  compareMatrixByElement(prompt1, result);
}

TEST(MatrixCalcComplementsTest, test39) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt0(rows0, cols0);

  ASSERT_THROW(prompt0.CalcComplements(), std::logic_error);
}

TEST(MatrixInverseMatrixTest, test40) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 4;
  constexpr double prompt_num[][4] = {
      {0, 1, 2, 3}, {1, 4, 10, 20}, {2, 5, 9, 12}, {3, 10, 14, 16}};

  constexpr double prompt_key[][4] = {
      {-48. / 19, 2. / 19, 10. / 19, -1. / 19},
      {-18. / 19, 11. / 38, -20. / 19, 23. / 38},
      {2, -0.5, 1, -0.5},
      {-13. / 19, 9. / 38, -6. / 19, 5. / 38}};

  S21Matrix prompt0(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt0(i, j) = prompt_num[i][j];

  S21Matrix prompt1(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = prompt_key[i][j];

  S21Matrix result;

  ASSERT_NO_THROW(result = prompt0.InverseMatrix());

  compareMatrixByElement(prompt1, result);
}

TEST(MatrixInverseMatrixTest, test41) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt0(rows0, cols0);

  ASSERT_THROW(prompt0.InverseMatrix(), std::logic_error);
}

TEST(MatrixInverseMatrixTest, test42) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 4;

  S21Matrix prompt0(rows0, cols0);

  ASSERT_THROW(prompt0.InverseMatrix(), std::logic_error);
}

TEST(MatrixEqOverloadTest, test43) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1 = prompt;

  EXPECT_EQ(prompt1 == prompt, SUCCESS);
}

TEST(MatrixSumOverloadTest, test44) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j)
      prompt_total(i, j) = prompt(i, j) + prompt1(i, j);

  ASSERT_NO_THROW(prompt += prompt1);
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixSubOverloadTest, test45) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j)
      prompt_total(i, j) = prompt(i, j) - prompt1(i, j);

  ASSERT_NO_THROW(prompt -= prompt1);
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixMulNumberOverloadTest, test46) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  constexpr double mul_num = 0.333;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt_total(i, j) = prompt(i, j) * mul_num;

  ASSERT_NO_THROW(prompt *= mul_num);
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixMulMatrixOverloadTest, test47) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(cols0, rows0);

  for (int i = 0; i < cols0; ++i)
    for (int j = 0; j < rows0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, rows0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < rows0; ++j)
      for (int k = 0; k < cols0; ++k)
        prompt_total(i, j) += prompt(i, k) * prompt1(k, j);

  ASSERT_NO_THROW(prompt *= prompt1);

  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixSumOverloadTest, test48) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j)
      prompt_total(i, j) = prompt(i, j) + prompt1(i, j);

  ASSERT_NO_THROW(prompt = prompt + prompt1);
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixSubOverloadTest, test49) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(rows0, cols0);

  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j)
      prompt_total(i, j) = prompt(i, j) - prompt1(i, j);

  ASSERT_NO_THROW(prompt = prompt - prompt1);
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixMulNumberOverloadTest, test50) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  constexpr double mul_num = 0.333;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, cols0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt_total(i, j) = prompt(i, j) * mul_num;

  ASSERT_NO_THROW(prompt = prompt * mul_num);
  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixMulMatrixOverloadTest, test51) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(cols0, rows0);

  for (int i = 0; i < cols0; ++i)
    for (int j = 0; j < rows0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, rows0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < rows0; ++j)
      for (int k = 0; k < cols0; ++k)
        prompt_total(i, j) += prompt(i, k) * prompt1(k, j);

  ASSERT_NO_THROW(prompt = prompt * prompt1);

  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixSetRowsTest, test52) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);
  S21Matrix prompt1(rows0 * 2, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) {
      prompt(i, j) = distr(gen);
      prompt1(i, j) = prompt(i, j);
    }

  ASSERT_NO_THROW(prompt.setRows(prompt.getRows() * 2));

  compareMatrixByElement(prompt, prompt1);
}

TEST(MatrixSetRowsTest, test53) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 4;

  S21Matrix prompt(rows0, cols0);
  S21Matrix prompt1(cols0 / 2, rows0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) {
      prompt(i, j) = distr(gen);
      if (i < prompt1.getRows() && j < prompt1.getCols())
        prompt1(i, j) = prompt(i, j);
    }

  ASSERT_NO_THROW(prompt.setRows(prompt.getRows() / 2));

  compareMatrixByElement(prompt, prompt1);
}

TEST(MatrixSetColsTest, test54) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 3;

  S21Matrix prompt(rows0, cols0);
  S21Matrix prompt1(rows0, cols0 * 2);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) {
      prompt(i, j) = distr(gen);
      prompt1(i, j) = prompt(i, j);
    }

  ASSERT_NO_THROW(prompt.setCols(prompt.getCols() * 2));

  compareMatrixByElement(prompt, prompt1);
}

TEST(MatrixSetRowsTest, test55) {
  using namespace my_matrix;
  constexpr int rows0 = 4;
  constexpr int cols0 = 4;

  S21Matrix prompt(rows0, cols0);
  S21Matrix prompt1(rows0, cols0 / 2);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) {
      prompt(i, j) = distr(gen);
      if (i < prompt1.getRows() && j < prompt1.getCols())
        prompt1(i, j) = prompt(i, j);
    }

  ASSERT_NO_THROW(prompt.setCols(prompt.getCols() / 2));

  compareMatrixByElement(prompt, prompt1);
}

TEST(MatrixStressTest, test56) {
  using namespace my_matrix;
  constexpr int rows0 = 1000;
  constexpr int cols0 = 100;

  S21Matrix prompt(rows0, cols0);

  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt(i, j) = distr(gen);

  S21Matrix prompt1(cols0, rows0);

  for (int i = 0; i < cols0; ++i)
    for (int j = 0; j < rows0; ++j) prompt1(i, j) = distr(gen);

  S21Matrix prompt_total(rows0, rows0);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < rows0; ++j)
      for (int k = 0; k < cols0; ++k)
        prompt_total(i, j) += prompt(i, k) * prompt1(k, j);

  ASSERT_NO_THROW(prompt = prompt * prompt1);

  compareMatrixByElement(prompt, prompt_total);
}

TEST(MatrixStressTest, test57) {
  using namespace my_matrix;
  constexpr int rows0 = 50;
  constexpr int cols0 = 50;

  S21Matrix prompt0(rows0, cols0);
  std::mt19937 gen(1111);
  std::uniform_real_distribution<> distr(-10., 10.);
  for (int i = 0; i < rows0; ++i)
    for (int j = 0; j < cols0; ++j) prompt0(i, j) = distr(gen);

  ASSERT_NO_THROW(prompt0.InverseMatrix());
}