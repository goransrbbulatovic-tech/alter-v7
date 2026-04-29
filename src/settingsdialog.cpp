#include "settingsdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFrame>
#include <QTimer>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
{
    m_origTheme = Theme::instance().current();

    setWindowTitle(TR("Podešavanja", "Settings"));
    setFixedSize(420, 380);
    setModal(true);

    QVBoxLayout *main = new QVBoxLayout(this);
    main->setSpacing(14);
    main->setContentsMargins(24, 20, 24, 18);

    // Naslov
    QLabel *lblTitle = new QLabel(TR("⚙  Podešavanja programa", "⚙  Program Settings"));
    lblTitle->setStyleSheet("font-size:16px; font-weight:800; color:#60a5fa;");
    main->addWidget(lblTitle);

    QFrame *sep = new QFrame();
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
                       "stop:0 transparent, stop:0.3 #2563eb, stop:0.7 #2563eb, stop:1 transparent);"
                       "border:none; max-height:2px;");
    main->addWidget(sep);

    // ── Tema ─────────────────────────────────────────────────────
    QGroupBox *grpTheme = new QGroupBox(TR("Izgled / Tema", "Appearance / Theme"));
    QVBoxLayout *thL = new QVBoxLayout(grpTheme);
    thL->setSpacing(8);

    cbTheme = new QComboBox();
    cbTheme->addItem("🌑  " + TR("Tamna (Dark)", "Dark"));
    cbTheme->addItem("☀️  " + TR("Svijetla (Light)", "Light"));
    cbTheme->addItem("🎬  " + TR("Cinema (Zlatna)", "Cinema (Gold)"));
    cbTheme->addItem("🔷  " + TR("Plava čelik (Blue Steel)", "Blue Steel"));
    cbTheme->setCurrentIndex((int)Theme::instance().current());
    cbTheme->setMinimumHeight(36);

    QLabel *lblThemeInfo = new QLabel(TR(
        "Promjena teme se primijeni odmah bez ponovnog pokretanja.",
        "Theme change is applied immediately without restart."));
    lblThemeInfo->setStyleSheet("color: #4a5e85; font-size: 11px; font-style:italic;");
    lblThemeInfo->setWordWrap(true);

    thL->addWidget(cbTheme);
    thL->addWidget(lblThemeInfo);
    main->addWidget(grpTheme);

    // ── Jezik ─────────────────────────────────────────────────────
    QGroupBox *grpLang = new QGroupBox(TR("Jezik / Language", "Language / Jezik"));
    QVBoxLayout *lgL = new QVBoxLayout(grpLang);
    lgL->setSpacing(8);

    cbLang = new QComboBox();
    cbLang->addItem("🇧🇦  Srpski");
    cbLang->addItem("🇬🇧  English");
    cbLang->setCurrentIndex(Lang::instance().isEN() ? 1 : 0);
    cbLang->setMinimumHeight(36);

    QLabel *lblLangInfo = new QLabel(TR(
        "Promjena jezika osvježava cijelo sučelje odmah.",
        "Language change refreshes the entire interface immediately."));
    lblLangInfo->setStyleSheet("color: #4a5e85; font-size: 11px; font-style:italic;");
    lblLangInfo->setWordWrap(true);

    lgL->addWidget(cbLang);
    lgL->addWidget(lblLangInfo);
    main->addWidget(grpLang);

    main->addStretch();

    // ── Dugmad ────────────────────────────────────────────────────
    QFrame *sep2 = new QFrame();
    sep2->setFrameShape(QFrame::HLine);
    sep2->setStyleSheet("background:#1e2535; border:none; max-height:1px;");
    main->addWidget(sep2);

    QHBoxLayout *btnL = new QHBoxLayout();
    btnClose = new QPushButton(TR("Zatvori", "Close"));
    btnApply = new QPushButton(TR("✔  Primijeni", "✔  Apply"));
    btnApply->setObjectName("btnDodaj");
    btnApply->setMinimumWidth(120);
    btnL->addWidget(btnClose);
    btnL->addStretch();
    btnL->addWidget(btnApply);
    main->addLayout(btnL);

    connect(btnApply, &QPushButton::clicked, this, &SettingsDialog::onApply);
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);

    // Live preview teme dok se bira (bez primjene)
    connect(cbTheme, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SettingsDialog::onPreviewTheme);
}

void SettingsDialog::onPreviewTheme(int index) {
    // Odmah primijeni temu za preview, bez čuvanja
    Theme::instance().set((Theme::ThemeType)index);
}

void SettingsDialog::onApply() {
    // Primijeni temu
    Theme::ThemeType newTheme = (Theme::ThemeType)cbTheme->currentIndex();
    Theme::instance().set(newTheme);

    // Primijeni jezik
    Lang::Language newLang = (cbLang->currentIndex() == 1) ? Lang::EN : Lang::SR;
    Lang::instance().setLanguage(newLang);

    emit settingsApplied();

    // Ažuriraj naslov dijaloga
    setWindowTitle(TR("Podešavanja", "Settings"));
    btnApply->setText(TR("✔  Primijeni", "✔  Apply"));
    btnClose->setText(TR("Zatvori", "Close"));
}
