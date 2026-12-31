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
 * - 技术精进：算法为长远； AI是科技最强生产力
 * - 每天花在技术提升上的时间至少2小时,1小时用于算法实现,1小时用于AI,一个长久的积累,一个短期的提升。
 * - 不可复制粘贴,每一行代码都要自己实现,每一次代码实现都是一次锻炼机会
 * - 学以致用，才会发生改变，更何况不学
 */
using namespace std;

/**
【LeetCode】27. 移除元素
https://leetcode.cn/problems/remove-element/description/

给你一个数组 nums 和一个值 val，你需要 原地 移除所有数值等于 val
的元素。元素的顺序可能发生改变。然后返回 nums 中与 val 不同的元素的数量。

假设 nums 中不等于 val 的元素数量为 k，要通过此题，您需要执行以下操作：

更改 nums 数组，使 nums 的前 k 个元素包含不等于 val 的元素。nums
的其余元素和nums 的大小并不重要。 返回 k。

用户评测：
评测机将使用以下代码测试您的解决方案：
int[] nums = [...]; // 输入数组
int val = ...; // 要移除的值
int[] expectedNums = [...]; // 长度正确的预期答案。
                            // 它以不等于 val 的值排序。

int k = removeElement(nums, val); // 调用你的实现
assert k == expectedNums.length;
sort(nums, 0, k); // 排序 nums 的前 k 个元素
for (int i = 0; i < k; i++) {
    assert nums[i] == expectedNums[i];
}
如果所有的断言都通过，你的解决方案将会 通过。


示例 1：
输入：nums = [3,2,2,3], val = 3
输出：2, nums = [2,2,_,_]
解释：你的函数应该返回 k = 2, 并且 nums 中的前两个元素均为 2。
你在返回的 k 个元素之外留下了什么并不重要（因此它们并不计入评测）。

示例 2：
输入：nums = [0,1,2,2,3,0,4,2], val = 2
输出：5, nums = [0,1,4,0,3,_,_,_]
解释：你的函数应该返回 k = 5，并且 nums 中的前五个元素为 0,0,1,3,4。
注意这五个元素可以任意顺序返回。
你在返回的 k 个元素之外留下了什么并不重要（因此它们并不计入评测）。

提示：
0 <= nums.length <= 100
0 <= nums[i] <= 50
0 <= val <= 100
 */

/**
 * 1、审题：输入一个数组nums和一个目标值val，现在需要将数组中所有不等于val的元素进行移除掉
 * -
 * 假设数组中存在k个不等于val的元素，则最后需要保证nums中前面的k个元素都不等于val值，数组中后面的元素可以不管
 * 2、解题：
 * 1）暴力解法：使用一个临时数组temp保存所有不等于val的数组，
 * - 遍历原始数组nums，遇到不等于val值的元素，则添加到临时数组temp中，遍历完后将临时数组中的元素复制给原始数组nums即可
 * 2）双指针替换法：
 * -遍历数组-fori，使用一个标记为pos记录等于val的位置（默认pos=-1），当遇到等于val值的元素时，进行首次赋值i
 * - 当遇到不等于val值的元素时，判断pos值的大小，如果等于-1则不处理，
 * - 如果不等于-1，则当前遍历位置的元素需要和pos位置的val值元素进行交换处理
 * - 交换完后，pos需要往后继续寻找下一个等于val的元素位置并赋值
 */

void mySwap(vector<int> &nums, int i, int pos) {
  int temp = nums[i];
  nums[i] = nums[pos];
  nums[pos] = temp;
}

int removeElement1(vector<int> &nums, int val) {

  int pos = -1;
  int res = 0;

  for (int i = 0; i < nums.size(); i++) {

    // 判断遍历的元素是否等于val值
    if (nums[i] != val) {
      res++;

      if (pos != -1 && pos < i) { // 前面存在等于val的的元素，需要交换
        mySwap(nums, i, pos);

        // 交换完后，继续寻找下一个
        while (val != nums[pos] && pos < nums.size()) {
          pos++;
        }
      }

    } else if (pos == -1) { // 第一次遇到等于val的需要移除的元素，保存下他的下标位置
      pos = i;
    }
  }

  return res;
}

/**
 * 解法2： 直接在原始数组上进行元素的移动
 * - 定义一个变量k，在遍历nums数组时，当遇到不等于val值的元素时，则将该值赋予当前k位置的去，并且k++，
 * - 也就不用管k的移动位置了
 */
int removeElement(vector<int> &nums, int val) {
  int k = 0;
  for (int i = 0; i < nums.size(); i++) {
    if (nums[i] != val) {
      nums[k++] = nums[i];
    }
  }

  return k;
}

int main() {
  std::cout << "《Algorithm Interview》" << std::endl;

  vector<int> nums{3, 2, 2, 3};
  auto res = removeElement(nums, 2);
  std::cout << "res:" << res << std::endl;

  // 遍历1维数组
  for (auto ele : nums) {
    std::cout << ele << ",";
  }
  std::cout << std::endl;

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