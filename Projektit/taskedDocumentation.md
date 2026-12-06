## Final Project | Tasked
**This document keeps track of `QT User Interface Programming`'s final project.**  
Click  [**Here**][github-tasked] to get to my Github repository and straight to this project's folder.  
Click [**Here**][github-tasked-doc] to find this documentation from that Github repository.
- **Week 6 of the course | 30.11. - 6.12.2026**  

 Decided to name the project **Tasked**. The program is an To do app, which keeps lists of all the stuff I need to be doing or remember.  
I used the previous exercise `Harjoitus 4 - monitoimisovellus` as the base for this project. I removed the clock completely, and trimmed down the functions from the markdown editor, and just basically used markdown as the format which the files are saved as. 
I also used a separate style file (`styles.qss`) for styling the app, so the `tasked.cpp` only contains the actual code, so both the c++ and qss are more readable on their own files.  

---  

**Description of the app's features**  
The app offers much sleeker graphical interface, which allows user to easily add new lists, remove old ones or edit already existing lists. User can add new items to the list by simply writing it to the text field when list is open, and adding it by hitting `Enter` or pressing `Add` button next to the text field. By `right-clicking` list from the home view, user can rename it, or delete it. The same feature also exists for the items inside the list. User can reorder items by drag-&-drop the item to whatever order user wants.  
When editing a list, user can toggle `Text Editor` on from `Edit as text` button, and it opens the markdown editor, with `editor`-view and `preview`-view. The `Edit` button on Navigation bar only appears when on the `Text Editor`, and all the functions under it works only on that mode, and keyboard shortcuts also work.  

 **Problems/Bugs**  
- When resizing the program window smaller, in `Edit as text`-mode, the options for bold, italic, lists and tasks can be hidden as the `QToolBar` cannot wrap vertically. The fix for this problem could be that I'd use `FlowLayout` with basic QPushButtons, so when buttons won't fit on the window horizontally, they'd wrap to the next row, and everything would be visible at any window size. However I did not have enough time for messing with this, but it's a possible fix if I ever decide to further develop this app.  

---  
**`NOTE!`**  
When editing a file through the `Text Editor`, the autosave **does NOT work** and user needs to save the file manually for the changes to submit.  
The `Text Editor` or `Edit as text` mode is also pretty useless on this, but decided from the start that I'd keep that as an option for editing, but it doesn't really give any edge over the more stylish editing which is the default. The `Text Editor` actually makes the editing more messy, frustating and not as visually pleasing, but it's there, and atleast user can check from there how it actually formats and saves the lists as markdown (.md) files.  

[github-tasked]: https://github.com/jagheterhermanni/Qt-User-Inteface-Programming/tree/2616624a24b4f6d77d2f366facccbdc8b62658f9/Projektit/Tasked

[github-tasked-doc]: https://github.com/jagheterhermanni/Qt-User-Inteface-Programming/blob/2616624a24b4f6d77d2f366facccbdc8b62658f9/Project%20(Tasked)%20Documentation%20-%20English.pdf