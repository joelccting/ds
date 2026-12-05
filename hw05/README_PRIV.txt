PowerShell
> Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser

# 生成 1.in, 1.ans ~ 20.in, 20.ans 指定輸出到 stress11 資料夾，並設定起始隨機種子為 42
python gen1.py 50 stress11 42