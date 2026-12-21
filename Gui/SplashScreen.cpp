/* ***** BEGIN LICENSE BLOCK *****
 * This file is part of Natron <https://natrongithub.github.io/>,
 * (C) 2018-2027 The Natron developers
 * (C) 2013-2018 INRIA and Alexandre Gauthier-Foichat
 *
 * Natron is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * Natron is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Natron.  If not, see <http://www.gnu.org/licenses/gpl-2.0.html>
 * ***** END LICENSE BLOCK ***** */

// ***** BEGIN PYTHON BLOCK *****
// from <https://docs.python.org/3/c-api/intro.html#include-files>:
// "Since Python may define some pre-processor definitions which affect the standard headers on some systems, you must include Python.h before any standard headers are included."
#include <Python.h>
// ***** END PYTHON BLOCK *****

#include "SplashScreen.h"

#include <ctime>
#include <stdexcept>

CLANG_DIAG_OFF(deprecated)
#include <QPainter>
#include <QFont>
#include <QFontMetrics>
#include <QStyleOption>
#include <QApplication>

#include <QScreen>

CLANG_DIAG_ON(deprecated)

#include "Engine/AppManager.h" // appPTR
#include "Global/PhenomenonBrand.h"

#ifdef DEBUG
#include "Global/FloatingPointExceptions.h"
#endif

NATRON_NAMESPACE_ENTER

SplashScreen::SplashScreen(const QString & filePath)
    : QWidget(0, Qt::FramelessWindowHint)
    , _pixmap()
    , _text()
    , _versionString()
{
    _versionString = QString::fromUtf8("v" PHENOMENON_VERSION "  |  Development preview");
    // Original text-led startup screen for this fork; the engine version is retained separately.
    (void)filePath;

    setAttribute( Qt::WA_TransparentForMouseEvents );
    setAttribute(Qt::WA_TranslucentBackground, true);
    if ( appPTR && appPTR->isDialogsDisabled() ) {
        // --no-dialogs (scripts and tests): do not steal the focus from the user's work
        setAttribute(Qt::WA_ShowWithoutActivating);
    }

    _pixmap = QPixmap(640, 300);
    _pixmap.fill(QColor(17, 23, 31));
    _scale = 1.;
    if (_scale != 1.) {
        _pixmap = _pixmap.scaled( int(_pixmap.width() * _scale), int(_pixmap.height() * _scale),
                                 Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    resize( _pixmap.width(), _pixmap.height() );
    {
#ifdef DEBUG
        boost_adaptbx::floating_point::exception_trapping trap(0);
#endif
        show();
    }

    QScreen* desktop = QGuiApplication::primaryScreen();
    QRect screen = desktop->availableGeometry();
    move(screen.width() / 2 - width() / 2, screen.height() / 2 - height() / 2);
}

void
SplashScreen::updateText(const QString & text)
{
    _text = text;
    {
#ifdef DEBUG
        boost_adaptbx::floating_point::exception_trapping trap(0);
#endif
        update();
        QCoreApplication::processEvents();
    }
}

void
SplashScreen::paintEvent(QPaintEvent*)
{
    QStyleOption opt;

    opt.initFrom(this);
    QPainter p(this);

    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);

    p.drawPixmap(0, 0, _pixmap);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.fillRect(QRect(32, 36, 54, 4), QColor(75, 191, 199));
    QFont title(p.font());
    title.setPixelSize(47);
    title.setWeight(QFont::DemiBold);
    p.setFont(title);
    p.setPen(QColor(240, 245, 248));
    p.drawText(QRect(32, 50, 576, 80), Qt::AlignLeft | Qt::AlignVCenter,
               QString::fromUtf8(PHENOMENON_DISPLAY_NAME));
    QFont detail(p.font());
    detail.setPixelSize(15);
    detail.setWeight(QFont::Normal);
    p.setFont(detail);
    p.setPen(QColor(158, 181, 196));
    p.drawText(QRect(35, 136, 570, 30), Qt::AlignLeft | Qt::AlignVCenter,
               tr("Moonstream Pictures  |  Based on Natron"));
    p.fillRect(QRect(35, 194, 570, 1), QColor(61, 75, 88));
    p.setPen(QColor(232, 238, 242));
    const QFontMetrics metrics(p.font());
    p.drawText(QRect(35, 206, 570, 30), Qt::AlignLeft | Qt::AlignVCenter,
               metrics.elidedText(_text, Qt::ElideRight, 570));
    p.setPen(QColor(130, 151, 164));
    p.drawText(QRect(35, 250, 570, 26), Qt::AlignLeft | Qt::AlignVCenter, _versionString);
}

LoadProjectSplashScreen::LoadProjectSplashScreen(const QString & filePath)
    : QWidget(0, Qt::SplashScreen)
    , _pixmap()
    , _text()
    , _projectName(filePath)
{
    setAttribute( Qt::WA_TransparentForMouseEvents );
    setAttribute(Qt::WA_TranslucentBackground, true);

    _pixmap.load( QString::fromUtf8(":Resources/Images/loadProjectSplashscreen.png") );

    _scale = 1.;
    if (_scale != 1.) {
        _pixmap = _pixmap.scaled( int(_pixmap.width() * _scale), int(_pixmap.height() * _scale),
                                 Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    resize( _pixmap.width(), _pixmap.height() );
    show();

    QScreen* desktop = QGuiApplication::primaryScreen();
    QRect screen = desktop->availableGeometry();
    move(screen.width() / 2 - width() / 2, screen.height() / 2 - height() / 2);
}

void
LoadProjectSplashScreen::updateText(const QString & text)
{
    _text = text;
    update();
    {
#ifdef DEBUG
        boost_adaptbx::floating_point::exception_trapping trap(0);
#endif
        AppManager::NestedEventLoopRAII nestedLoop; // a quit waits until this returns (#1786)
        QCoreApplication::processEvents();
    }
}

void
LoadProjectSplashScreen::paintEvent(QPaintEvent* /*e*/)
{
    QStyleOption opt;

    opt.initFrom(this);
    QPainter p(this);

    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);

    p.drawPixmap(0, 0, _pixmap);
    p.setPen(Qt::white);
    p.drawText(QPointF(250 * _scale, _pixmap.height() - 51 * _scale), _text);

    QString loadString( tr("Loading ") );
    QFontMetrics fm = p.fontMetrics();
    QPointF loadStrPos(300 * _scale, _pixmap.height() / 2.);
    p.drawText(QPointF(loadStrPos.x() + (fm.horizontalAdvance(loadString) + 5) * _scale, _pixmap.height() / 2.), _projectName);
    p.setPen( QColor(243, 137, 0) );
    p.drawText(loadStrPos, loadString);
}

NATRON_NAMESPACE_EXIT

NATRON_NAMESPACE_USING
#include "moc_SplashScreen.cpp"
