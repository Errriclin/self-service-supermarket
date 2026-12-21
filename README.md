# 无人超市管理系统 · Self-Service Supermarket

**林霄 / Xiao Lin · 2025 年春 · 大一课程设计 · v1.3 公开存档**

这是我学编程以来的第一个大作业。那时我还不会把程序拆成多个文件，原版 2,595 行代码全写在 main.cpp 里。我几乎全程手写，偶尔带着报错去问 DeepSeek。不会做图形界面，我就用 printf 给超市做了一块蓝色的招牌。

![蓝色 WELCOME 字符画和主菜单](screenshots/01-WELCOME.png)

## 逛一圈

- 顾客可以浏览商品，把商品加入链表购物车，结算时享受会员和水果组合优惠，还能领取赠品、查看公告和留言。
- 管理员可以补货、调价、清理过期商品、发布公告，查看销售额和利润。
- 数据保存在本地文本文件中。菜单选 5 可以读到 2025 年 4 月 21 日的更新日志。

## 在 Windows 上运行

安装 Visual Studio 2022 的“使用 C++ 的桌面开发”工作负载。在 **x64 Native Tools Command Prompt for VS 2022** 中切换到仓库根目录，运行 `start.cmd`。推荐使用 Windows Terminal。程序以 C 风格编写，含 new 和 delete，需要 C++ 编译器。

| 入口 | 演示用户名 | 演示密码 |
| --- | --- | --- |
| 1 · 用户登录 | guest | Demo123 |
| 3 · 管理员登录 | manager | Demo456 |

首次运行会把 demo 中的虚构数据复制到 run，后续运行保留本地变化。需要重新体验时，退出后将 run 改名备份，再运行脚本。密码以明文保存在本地，请只用虚构信息。此项目仅供学习，请勿用于真实交易。

## 留给现在的我一道题

把 11 份单价 8 元的 apple 加进购物车，水果小计正好 88 元。预览判断的是大于 88，结账判断的却是大于等于 88。只考虑水果组合优惠，两处分别算出 88 元和 83.60 元。188 元处也有类似差异。我保留了这段逻辑，作为学习边界测试的例子。

![1.3 更新日志](screenshots/02-v1.3.png)

## 关于这个版本

公开版保留原有单文件结构。移除了私人联系方式和原始数据，源码转为 UTF-8，调整了宏间空格、欢迎页转义和单字符菜单输入。截图用运行输出按终端样式重现，省略了私人联系方式。原始报告和编译产物未收录。

## My first programming project

I built this Windows console supermarket in my first year at university. I wrote almost all of it by hand, occasionally asking DeepSeek about compiler errors. The store has a linked-list cart, inventory tracking, discounts and sales reports. The interface is in Chinese.

Run `start.cmd` from a Visual Studio 2022 x64 Native Tools Command Prompt with the Desktop development with C++ workload installed. Use the fictional accounts above. Passwords are stored in plain text. This is a learning project with known pricing edge cases, intended for local demos only.

I even picked a color for goodbye.

![Pink GOODBYE lettering](screenshots/03-GOODBYE.png)
