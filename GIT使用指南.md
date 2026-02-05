# Git 本地版本管理指南

## 日常开发流程

### 1. 开始新功能前
```bash
# 创建新分支
git checkout -b 功能描述

# 例如：
git checkout -b fix-power-consumption
```

### 2. 修改代码后
```bash
# 查看修改了什么
git status

# 添加修改的文件
git add .

# 提交修改
git commit -m "详细描述修改内容"
```

### 3. 如果改坏了想撤销

#### 情况1：还没有git add
```bash
# 恢复所有文件到上次提交的状态
git checkout -- .
```

#### 情况2：已经git add，但还没commit
```bash
# 取消暂存
git reset HEAD .

# 恢复文件
git checkout -- .
```

#### 情况3：已经commit了，想回退
```bash
# 查看历史
git log --oneline

# 回退到指定版本（保留修改）
git reset 提交ID

# 或完全回退（丢弃修改）
git reset --hard 提交ID
```

### 4. 功能开发完成
```bash
# 切回主分支
git checkout master

# 合并功能分支
git merge 功能分支名

# 删除功能分支（可选）
git branch -d 功能分支名
```

## 常用命令速查

| 命令 | 说明 |
|------|------|
| `git status` | 查看当前状态 |
| `git add .` | 添加所有修改 |
| `git commit -m "说明"` | 提交修改 |
| `git log --oneline` | 查看提交历史 |
| `git checkout -b 分支名` | 创建并切换分支 |
| `git checkout 分支名` | 切换分支 |
| `git branch` | 查看所有分支 |
| `git diff` | 查看修改内容 |
| `git checkout -- .` | 撤销工作区修改 |
| `git reset --hard HEAD` | 完全回退到上次提交 |

## 推荐工作流程

1. **每天开始工作前：** 提交昨天的工作
   ```bash
   git add .
   git commit -m "昨天完成的工作描述"
   ```

2. **重要功能修改前：** 创建新分支
   ```bash
   git checkout -b 功能名
   ```

3. **每完成一个小功能：** 提交一次
   ```bash
   git add .
   git commit -m "完成了什么"
   ```

4. **修改成功后：** 合并到主分支
   ```bash
   git checkout master
   git merge 功能名
   ```

5. **定期打标签：** 标记重要版本
   ```bash
   git tag -a v1.0 -m "版本1.0正式发布"
   ```

## 紧急恢复

如果项目彻底坏了，想回到最初状态：
```bash
git reset --hard 864fe28
```

如果想回到上一次提交：
```bash
git reset --hard HEAD~1
```

## 注意事项

- ⚠️ `git reset --hard` 会**永久删除**修改，使用前要三思
- ✅ 建议使用分支开发，主分支保持稳定
- ✅ 提交信息要写清楚，方便以后查找
- ✅ 重要节点打标签，方便快速回退
