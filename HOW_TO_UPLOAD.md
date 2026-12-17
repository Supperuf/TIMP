# Публикация в существующем репозитории Supperuf/TIMP

1. Распакуйте архив TIMP_GitHub.zip. Появится каталог TIMP_upload.
2. Установите Git for Windows, если Git ещё не установлен.
3. Откройте PowerShell в папке, где лежит каталог TIMP_upload.
4. Выполните команды:

```powershell
git clone https://github.com/Supperuf/TIMP.git TIMP_repo
Copy-Item -Path .\TIMP_upload\Lab1,.\TIMP_upload\Lab2,.\TIMP_upload\Lab3,.\TIMP_upload\Lab4,.\TIMP_upload\.github,.\TIMP_upload\README.md -Destination .\TIMP_repo -Recurse -Force
Get-Content .\TIMP_upload\.gitignore | Add-Content .\TIMP_repo\.gitignore
Set-Location .\TIMP_repo
git add Lab1 Lab2 Lab3 Lab4 .github README.md .gitignore
git status
git commit -m "Add TIMP laboratory projects 1-4"
git push origin main
```

Git может попросить войти в GitHub через браузер. Не используйте `--force`.

5. Проверьте, что на https://github.com/Supperuf/TIMP появились Lab1, Lab2,
   Lab3, Lab4, README.md, .github/workflows.
6. Откройте Actions, дождитесь завершения Unit tests и Doxygen documentation.
   Если статус красный, откройте лог ошибки. Нажмите на успешный запуск и
   скачайте артефакты test-results и doxygen-docs.
7. Подайте преподавателю обновлённые PDF-отчёты и ссылку на репозиторий.

Старые файлы в корне репозитория не удаляются. Новые данные лежат по
отдельным каталогам Lab1–Lab4. Перед коммитом проверьте git status.
