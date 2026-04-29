#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include "theme.h"
#include "lang.h"

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(QWidget *parent = nullptr);

signals:
    void settingsApplied();

private slots:
    void onApply();
    void onPreviewTheme(int index);

private:
    QComboBox   *cbTheme;
    QComboBox   *cbLang;
    QPushButton *btnApply;
    QPushButton *btnClose;
    QLabel      *lblPreview;
    Theme::ThemeType m_origTheme;
};

#endif
