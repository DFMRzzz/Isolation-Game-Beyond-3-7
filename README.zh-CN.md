# 超越 3/7 界的隔离博弈

**DFMRzzz · 研究统筹 · 预印本 v1.0-rc4**

[中文长稿](paper/Q1955-full-zh.pdf) · [一页导读](paper/Q1955-guide-zh.pdf) · [英文长稿](paper/Q1955-full-en.pdf)

DFMRzzz 负责研究目标与项目统筹。AI 智能体实质性参与数学发现、证明、核验、编程和写作。未经外部同行评审。本版未授予再分发许可。

这是独立于已冻结六页短稿的中英长稿候选版。长 PDF 为 paper/Q1955-full-en.pdf、paper/Q1955-full-zh.pdf；一页导读为 paper/Q1955-guide-zh.pdf。源码主入口是 paper/main-en.tex、paper/main-zh.tex、paper/guide-zh.tex。

## 已证范围
- 每个 n≥293 阶都有指数多个非同构树反例，两先手均超过 3/7 向上取整界。
- 一般树共同极限下界 47/108，上界 4/9−ε；存在统一正数 ε，尚未显式定量。54 点模块的局部票证可复验。
- H 类有连通见证保 87/200，两份手证；10/23 是历史基线。
- 三度树下界仍是 26/61，距本轮下界目标 3/7 差 1/427。13q 是指定构造确值。11.001 是非同构树数量按每增加 61 点计的渐近指数底下界，不是局长。
- 不称已确定各全类精确极限，不称已获外部同行评审。

公开证明索引为 PROOF-INDEX.md。旧短稿独立保留，由 short-edition-SHA256SUMS.txt 核对；本包不替换它。私下验收、对账表、账号链接与来往消息不在此包。见[许可说明](LICENCE-STATUS.md)。本工作含 AI 辅助。

编译要求 XeLaTeX 与标准数学宏、TikZ、fontspec、Latin Modern、Noto Serif CJK SC。验证需 Python 3.10+、Node 18+、GNU C++20 与 Bash。命令见英文 README；bash reproduce.sh 为有限验算，追加 --full 再生 54 点票证并逐字节对照。历史大规模枚举不是默认测试。108 点覆盖核验不等同于逐状态独立重跑整图；见 evidence/REPLAY-SCOPE.md。

若是精简版 TeX Live，提示缺少 xelatex.fmt，可用 fmtutil-user --byfmt xelatex 初始化用户格式，或使用完整发行版。
