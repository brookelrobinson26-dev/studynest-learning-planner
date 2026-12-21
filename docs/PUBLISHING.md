# Publish StudyNest to your own public GitHub repository

## 1. Prepare
Install Git and a C++17 compiler, sign into your GitHub account, and download the StudyNest_History.bundle file. The bundle has the project's incremental assisted-development commits. It does not represent previous personal contributions by the student.

Open PowerShell in the folder containing the bundle:

```powershell
git clone StudyNest_History.bundle StudyNest
cd StudyNest
git log --oneline
```

Run the build and test commands in README.md. Review and improve the project personally. For instance, add a test case or improve a prompt and explain why; update the README to reflect your actual experience. Commit meaningful changes as you complete them. Set up your own Git identity using your actual details if necessary. Do not change authorship of historical assisted commits.

```powershell
git status
git add .
git commit -m "Describe the actual improvement you made"
```

## 2. Create the repository
At github.com, sign in and create a new **public** repository, e.g. `studynest-learning-planner` (choose a unique name if needed). Leave the option to initialize the README, .gitignore and license unchecked since the project already contains files. Copy your new repository's HTTPS URL.

```powershell
git remote set-url origin https://github.com/YOUR-USERNAME/studynest-learning-planner.git
git push -u origin main
```

Replace the example username and repo name with your own, and authenticate when Git prompts. Refresh the repository page and check that README, screenshots, and commits appear.

## 3. Set up GitHub Projects
Open your account's Projects section, create a board named StudyNest Development, and transfer the tasks in PROJECT_BOARD.md to it. Make the board publicly accessible if your instructor needs access. Link it to the repository as appropriate. Update statuses truthfully as you finish each stage.

## 4. Finish submission
Update the presentation's GitHub repository field with your real public URL. Verify the link while signed out. Add the real Project board link to README if desired. Record your own spoken presentation including a specific challenge you faced and how you addressed it, plus your working demo. Submit the project ZIP, walkthrough video, presentation video and actual repository URL. An individual student does not need teammate ratings.
