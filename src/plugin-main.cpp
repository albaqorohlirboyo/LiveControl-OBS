
#include <obs-module.h>
#include <obs-frontend-api.h>
#include <plugin-support.h>

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE(PLUGIN_NAME, "en-US")

namespace
{
    constexpr const char *DOCK_ID = "livecontrol_obs_dock";

    QWidget *liveControlPanel = nullptr;

    QWidget *createLiveControlPanel()
    {
        auto *panel = new QWidget();
        panel->setMinimumSize(320, 480);

        panel->setStyleSheet(R"(
            QWidget {
                background-color: #17191f;
                color: #f2f2f2;
                font-family: "Segoe UI";
                font-size: 10pt;
            }

            QLabel#mainTitle {
                color: #ff9638;
                font-size: 21pt;
                font-weight: bold;
            }

            QLabel#subtitle {
                color: #9299a5;
                font-size: 9pt;
            }

            QFrame#separator {
                background-color: #343944;
                max-height: 1px;
                border: none;
            }

            QPushButton {
                background-color: #292e38;
                color: white;
                border: 1px solid #414754;
                border-radius: 7px;
                padding: 10px;
                font-weight: bold;
            }

            QPushButton:hover {
                background-color: #383f4c;
            }

            QPushButton#primary {
                background-color: #e9822d;
                border: none;
            }

            QPushButton#primary:hover {
                background-color: #ff9638;
            }
        )");

        auto *layout = new QVBoxLayout(panel);
        layout->setContentsMargins(18, 18, 18, 18);
        layout->setSpacing(12);

        auto *title = new QLabel("LIVECONTROL");
        title->setObjectName("mainTitle");

        auto *subtitle = new QLabel("LIVE PRODUCTION CONTROL");
        subtitle->setObjectName("subtitle");

        auto *separator = new QFrame();
        separator->setObjectName("separator");
        separator->setFrameShape(QFrame::HLine);

        auto *status = new QLabel(
            "LiveControl OBS berhasil dimuat."
        );

        auto *lyricsTitle = new QLabel("LYRICS CONTROL");
        auto *lyricsButton = new QPushButton("Buka Kontrol Lirik");

        auto *lowerTitle = new QLabel("LOWER THIRD");
        auto *lowerButton = new QPushButton("Buka Lower Third");

        auto *logoTitle = new QLabel("LOGO CONTROL");
        auto *logoButton = new QPushButton("Pengaturan Logo");

        auto *sceneTitle = new QLabel("SCENE CONTROL");
        auto *sceneButton = new QPushButton("Kontrol Scene");

        auto *version = new QLabel("LiveControl OBS 1.0.0");
        version->setObjectName("subtitle");

        layout->addWidget(title);
        layout->addWidget(subtitle);
        layout->addWidget(separator);
        layout->addWidget(status);

        layout->addSpacing(10);
        layout->addWidget(lyricsTitle);
        layout->addWidget(lyricsButton);

        layout->addWidget(lowerTitle);
        layout->addWidget(lowerButton);

        layout->addWidget(logoTitle);
        layout->addWidget(logoButton);

        layout->addWidget(sceneTitle);
        layout->addWidget(sceneButton);

        layout->addStretch();
        layout->addWidget(version);

        QObject::connect(
            lyricsButton,
            &QPushButton::clicked,
            panel,
            [status]() {
                status->setText(
                    "Modul kontrol lirik sedang dikembangkan."
                );
            }
        );

        QObject::connect(
            lowerButton,
            &QPushButton::clicked,
            panel,
            [status]() {
                status->setText(
                    "Modul Lower Third sedang dikembangkan."
                );
            }
        );

        QObject::connect(
            logoButton,
            &QPushButton::clicked,
            panel,
            [status]() {
                status->setText(
                    "Modul Logo Control sedang dikembangkan."
                );
            }
        );

        QObject::connect(
            sceneButton,
            &QPushButton::clicked,
            panel,
            [status]() {
                status->setText(
                    "Modul Scene Control sedang dikembangkan."
                );
            }
        );

        return panel;
    }
}

bool obs_module_load(void)
{
    liveControlPanel = createLiveControlPanel();

    const bool added = obs_frontend_add_dock_by_id(
        DOCK_ID,
        "LiveControl OBS",
        liveControlPanel
    );

    if (!added) {
        delete liveControlPanel;
        liveControlPanel = nullptr;

        blog(LOG_ERROR, "[LiveControl] Gagal membuat dock.");
        return false;
    }

    blog(LOG_INFO, "[LiveControl] Plugin berhasil dimuat.");

    return true;
}

void obs_module_unload(void)
{
    obs_frontend_remove_dock(DOCK_ID);
    liveControlPanel = nullptr;

    blog(LOG_INFO, "[LiveControl] Plugin dihentikan.");
}
