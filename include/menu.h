#ifndef MENU_H
#define MENU_H

void DisplayMenu(int selected);
void DisplayItem(int selected, const char *title, const char *quitLabel);

int ShowMenu(void);
int ShowItem(const char *title, const char *quitLabel);

#endif
