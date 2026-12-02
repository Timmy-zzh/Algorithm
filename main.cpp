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
【LeetCode】525. 连续数组
https://leetcode.cn/problems/contiguous-array/description/

给定一个二进制数组 nums , 找到含有相同数量的 0 和 1
的最长连续子数组，并返回该子数组的长度。

示例 1：
输入：nums = [0,1]
输出：2
说明：[0, 1] 是具有相同数量 0 和 1 的最长连续子数组。

示例 2：
输入：nums = [0,1,0]
输出：2
说明：[0, 1] (或 [1, 0]) 是具有相同数量 0 和 1 的最长连续子数组。

示例 3：
输入：nums = [0,1,1,1,1,1,0,0,0]
输出：6
解释：[1,1,1,0,0,0] 是具有相同数量 0 和 1 的最长连续子数组。

提示：
1 <= nums.length <= 105
nums[i] 不是 0 就是 1
 */

/**
 * 1、审题：输入一个数组，数组的元素值只有0或者1，现在要寻找一个子数组要求其中元素0和元素1的个数相同
 * - 并返回最长子数组的长度
 * 2、解题：
 * 题目要求找到一个子数组，其中元素0和1的数量相同，可以转换一下题目目标，将元素0元素转换成数字-1，这样所求的子数组的和就是0，和上一个题目相同的问题了
 * 因为要求目标子数组的最长长度，所以在遍历数组元素的时候使用变量sum保存遍历到的所有元素的累计和
 * 并在该累加值出现的时候记录当前元素的位置，使用map来保存，并初始化sum=0的元素位置为-1，这样在计算子数组长度的时候可以直接使用当前的下标位置减去之前元素和的下标位置
 * - 这样当遇到同样的sum值出现时，就可以相减得到满足条件的子数组的长度
 */
int findMaxLength(vector<int> &nums) {

  int sum = 0;
  std::map<int, int> sumCount;
  sumCount[0] = -1;
  int res = 0;

  for (int i = 0; i < nums.size(); i++) {
    sum += (nums[i] == 0 ? -1 : 1);
    std::cout << "i=" << i << " ,sum=" << sum << std::endl;

    if (sumCount.find(sum) != sumCount.end()) {
      int preI = sumCount[sum];
      res = max(res, i - preI);
      std::cout << "preI=" << preI << " ,res=" << res << std::endl;
    } else {
      sumCount[sum] = i;
    }
  }

  return res;
}

int main() {
  std::cout << "《剑指》" << std::endl;
  vector<int> nums = {0, 1, 1, 1, 1, 1, 0, 0, 0};
  int k = 100;
  auto res = findMaxLength(nums);
  std::cout << "res:" << res << std::endl;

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