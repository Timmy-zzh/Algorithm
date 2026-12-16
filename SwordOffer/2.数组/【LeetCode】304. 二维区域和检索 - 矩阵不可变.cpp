#include "src/bean.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <unordered_set>
#include <vector>

/**
 * 感想：
 * - 脑子得练才行,光看书,不动手写,那不行！效果打骨折。
 * - 多写,写思路,写想法,描述出来,自然就会思考的更清楚,更快速。写就是思考
 * - 一定不要留下疑问而继续,一定要要把问题彻底搞清楚。
 * - 想不明白的就画图辅助理解
 * - 技术精进：算法为长远； Qt,cpp技术为当下所需要,接着是架构设计
 * --
 * 每天花在技术提升上的时间至少2小时,1小时用于算法实现,1小时用于cpp和Qt,一个长久的积累,一个短期的提升。
 * - 不可复制粘贴,每一行代码都要自己实现,每一次代码实现都是一次锻炼机会
 * - 学以致用，才会发生改变，更何况不学
 */
using namespace std;

/**
【LeetCode】304. 二维区域和检索 - 矩阵不可变
https://leetcode.cn/problems/range-sum-query-2d-immutable/description/

给定一个二维矩阵 matrix，以下类型的多个请求：
计算其子矩形范围内元素的总和，该子矩阵的 左上角 为 (row1, col1) ，右下角 为
(row2, col2) 。 实现 NumMatrix 类： NumMatrix(int[][] matrix) 给定整数矩阵
matrix 进行初始化 int sumRegion(int row1, int col1, int row2, int col2) 返回
左上角 (row1, col1)、右下角 (row2, col2) 所描述的子矩阵的元素 总和 。

示例 1：
输入:
["NumMatrix","sumRegion","sumRegion","sumRegion"]
[[[[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]]],[2,1,4,3],[1,1,2,2],[1,2,2,4]]
输出:
[null, 8, 11, 12]

解释:
NumMatrix numMatrix = new
NumMatrix([[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]]);
numMatrix.sumRegion(2, 1, 4, 3); // return 8 (红色矩形框的元素总和)
numMatrix.sumRegion(1, 1, 2, 2); // return 11 (绿色矩形框的元素总和)
numMatrix.sumRegion(1, 2, 2, 4); // return 12 (蓝色矩形框的元素总和)

提示：
m == matrix.length
n == matrix[i].length
1 <= m, n <= 200
-105 <= matrix[i][j] <= 105
0 <= row1 <= row2 < m
0 <= col1 <= col2 < n
最多调用 104 次 sumRegion 方法
 */

/**
 * 解法二：采用矩阵叠加处理方案来实现，使用一个二维数组
 * sumMatrix[i][j]保存矩阵[0,0]到[i,j]矩阵范围的元素累加和 则
 * sumMatrix[i][j]的累加和可以拆解为： sumMatrix[i][j] = sumMatrix[i-1][j] +
 * sumMatrix[i][j-1] - sumMatrix[i-1][j-1] + matrix[i][j]
 */
class NumMatrix {
private:
  vector<vector<int>> sumMatrix;

public:
  NumMatrix(vector<vector<int>> &matrix) {

    for (vector<int> ele : matrix) {
      for (auto element : ele) {
        std::cout << element << ",";
      }
      std::cout << std::endl;
    }
    std::cout << std::endl;

    int row = matrix.size();    // 行
    int col = matrix[0].size(); // 列
    sumMatrix = vector<vector<int>>(row + 1, vector<int>(col + 1, 0));
    // sumMatrix = matrix;

    for (vector<int> ele : sumMatrix) {
      for (auto element : ele) {
        std::cout << element << ",";
      }
      std::cout << std::endl;
    }
    std::cout << std::endl;

    // 先处理第一行和第一列的累加和结果值
    // 第一行
    // for (int j = 0; j < col; j++) {
    //   sumMatrix[1][j + 1] = sumMatrix[1][j] + matrix[1][j];
    // }

    // // 第一列
    // for (int i = 0; i < row; i++) {
    //   sumMatrix[i + 1][1] = sumMatrix[i][1] + matrix[i][1];
    // }

    // 后面的数据
    for (int i = 0; i < row; i++) {
      for (int j = 0; j < col; j++) {
        int rowR = i + 1;
        int colR = j + 1;
        sumMatrix[rowR][colR] = sumMatrix[rowR - 1][colR] +
                                sumMatrix[rowR][colR - 1] -
                                sumMatrix[rowR - 1][colR - 1] + matrix[i][j];
      }
    }

    for (vector<int> ele : sumMatrix) {
      for (auto element : ele) {
        std::cout << element << ",";
      }
      std::cout << std::endl;
    }
    std::cout << std::endl;
  }

  /**
   * 解法二：矩阵范围的值，等于  sumMatrix[row2][col2] - 另外三个区域的麦积
   * 另外三个区域的麦积 = sumMatrix[row2][col1] + sumMatrix[row1][col2] -
   * sumMatrix[row1][col1]
   */
  int sumRegion(int row1, int col1, int row2, int col2) {
    int row1R = row1 + 1;
    int col1R = col1 + 1;
    int row2R = row2 + 1;
    int col2R = col2 + 1;

    return sumMatrix[row2R][col2R] - sumMatrix[row2R][col1R - 1] -
           sumMatrix[row1R - 1][col2R] + sumMatrix[row1R - 1][col1R - 1];
  }
};

// class NumMatrix {
// private:
//   vector<vector<int>> inMatrix;

// public:
//   NumMatrix(vector<vector<int>> &matrix) { inMatrix = matrix; }

//   /**
//    * 解法一，找到需要的区间范围，然后计算这个矩阵的累加和
//    * 使用双层for循环
//    */
//   int sumRegion(int row1, int col1, int row2, int col2) {
//     int sum = 0;
//     for (int i = row1; i <= row2; i++) {
//       for (int j = col1; j <= col2; j++) {
//         sum += inMatrix[i][j];
//       }
//     }

//     return sum;
//   }
// };

int main() {
  std::cout << "《剑指》" << std::endl;
  vector<int> nums = {1, 7, 3, 6, 5, 6};
  int k = 100;

  // [[[[3,0,1,4,2],[5,6,3,2,1],[1,2,0,1,5],[4,1,0,1,7],[1,0,3,0,5]]],[2,1,4,3],[1,1,2,2],[1,2,2,4]]

  vector<vector<int>> matrix = {{3, 0, 1, 4, 2},
                                {5, 6, 3, 2, 1},
                                {1, 2, 0, 1, 5},
                                {4, 1, 0, 1, 7},
                                {1, 0, 3, 0, 5}};
  NumMatrix numMatrix(matrix);

  int res = numMatrix.sumRegion(2, 1, 4, 3);
  std::cout << "(2,1,4,3) res:" << res << std::endl;

  res = numMatrix.sumRegion(1, 1, 2, 2);
  std::cout << "(1,1,2,2) res:" << res << std::endl;

  // auto res = pivotIndex(nums);
  // std::cout << "res:" << res << std::endl;

  // 遍历1维数组
  // for (auto ele : res)
  // {
  //   std::cout << ele << ",";
  // }
  // std::cout << std::endl;

  // 遍历2维数组
  // for (vector<int> ele : res)
  // {
  //   for (auto element : ele)
  //   {
  //     std::cout << element << ",";
  //   }
  //   std::cout << std::endl;
  // }
  // std::cout << std::endl;

  // std::cout << "map +++++++++++++++ " << std::endl;
  // for (auto ele : map)
  // {
  //   std::cout << ele.first << " ---- nextNodes: " << std::endl;
  //   for (auto ele : ele.second)
  //   {
  //     std::cout << ele;
  //     std::cout << std::endl;
  //   }

  //   std::cout << std::endl;
  // }
  // std::cout << std::endl;

  // std::cout << "inDegreeMap ============ " << std::endl;
  // for (auto ele : inDegreeMap)
  // {
  //   std::cout << ele.first << " ---- " << ele.second;
  //   std::cout << std::endl;
  // }
  // std::cout << std::endl;

  return 0;
}