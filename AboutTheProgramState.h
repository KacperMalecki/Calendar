#ifndef CALENDAR_ABOUTTHEPROGRAMSTATE_H
#define CALENDAR_ABOUTTHEPROGRAMSTATE_H

#include "ColorTheme.h"
#include "LanguageTable.h"
#include "ProgramState.h"
#include "Settings.h"
#include "TextFieldButton.h"
#include "TextureButton.h"

typedef struct{
    //  external data
    LanguageTable* languageTable;
    Settings* settings;
    ColorTheme* colorTheme;
    Font* font;
    char* errorMessageDest;
    Texture2D goBackTxtr;
    //  ui data
    Color backgroundColor;                          //  background
    TextFieldLocalized calendarTitle;               //  title text
    Color titleClr;
    TextureButton goBackButton;                     //  go back button
    Color aboutSectionClr;                          //  color for section titles
    Color aboutDataClr;                             //  color for the text content for any section
    Color hyperlinkClr;                             //  color for hyperlink button
    TextFieldLocalized authorSection;               //  author section
    TextField authorData;
    TextFieldLocalized releaseDateSection;          //  release date section
    TextField releaseDateData;
    TextFieldLocalized programmingLangSection;      //  programming language section
    TextField programmingLangData;
    TextFieldLocalized githubSection;               //  github section
    TextFieldButton githubLinkButton;
    TextFieldLocalized raylibInfo;                  //  raylib section
    TextFieldLocalized collegiumWitelonaInfo;       //  Collegium Witelona section

    //
    //  TODO:
}AboutTheProgramState;

void InitAboutTheProgramState(AboutTheProgramState* aboutTheProgramState, LanguageTable* languageTable, Settings* settings, ColorTheme* colorTheme, Font* font, char* errorMessage);
void RunAboutTheProgramState(AboutTheProgramState* aboutTheProgramState, ProgramState* currentProgramState);
void UnloadAboutTheProgramState(AboutTheProgramState* aboutTheProgramState);

#endif //CALENDAR_ABOUTTHEPROGRAMSTATE_H
