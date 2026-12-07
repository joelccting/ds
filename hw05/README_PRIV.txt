PowerShell
> Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser

# 生成 1.in, 1.ans ~ 20.in, 20.ans 指定輸出到 stress3 資料夾，並設定起始隨機種子為 42
python gen1.py 50 stress3 42

# 1. 生成 50 組測資與標準答案到 stress4 資料夾
python gen2.py 50 stress4