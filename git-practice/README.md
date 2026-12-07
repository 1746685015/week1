# Git 基础操作练习

## 操作过程
1. 克隆仓库并运行 `git status`，确认在 main 分支且工作区干净。
2. 创建学习笔记，使用 `git add` 暂存，再用 `git commit` 提交。
3. 在仓库根目录创建 `.gitignore` 并提交。
4. 使用 `git switch -c git-practice` 创建并切换练习分支，补充分支笔记并提交。
5. 使用 `git switch main` 切回主分支，再执行 `git merge git-practice`。此次合并为快进合并。
6. 使用 `git log --oneline` 查看提交历史，并使用 `git status` 检查工作区。

## 提交信息
- `docs: 添加 Git 练习笔记`
- `chore: 添加 Git 忽略规则`
- `docs: 补充 Git 分支学习笔记`
- `docs: 记录 Git 练习过程`

## 忽略规则
根目录 `.gitignore` 添加了 `node_modules`、`dist`、`.env` 和 `*.log`。这些规则用于忽略依赖目录、构建产物、环境文件和日志文件。

## 练习收获
理解了工作区的修改需要先暂存再提交，提交记录能追踪版本。分支适合隔离任务，完成后可以合并回主分支。`.gitignore` 用于排除未跟踪的指定文件，已经被 Git 跟踪的文件不会自动停止跟踪。
