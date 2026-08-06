#include <gui/containers/ModeWindow.hpp>
#include <touchgfx/Unicode.hpp>
#include <cstdio>
#include <cstring>

ModeWindow::ModeWindow()
{
	close();
}

void ModeWindow::initialize()
{
    ModeWindowBase::initialize();
}

void ModeWindow::openToPos()
{
	TextPosition.setVisible(true);
	TextPosition.invalidate();
	TextIdle.setVisible(false);
	TextIdle.invalidate();
	PositionBotonModal.setVisible(true);
	PositionBotonModal.invalidate();
	IdleBotonModal.setVisible(false);
	IdleBotonModal.invalidate();

	setVisible(true);
	setTouchable(true);
	invalidate();
}
void ModeWindow::openToIdle()
{
	TextPosition.setVisible(false);
	TextPosition.invalidate();
	TextIdle.setVisible(true);
	TextIdle.invalidate();
	IdleBotonModal.setVisible(true);
	IdleBotonModal.invalidate();
	PositionBotonModal.setVisible(false);
	PositionBotonModal.invalidate();

	setVisible(true);
	setTouchable(true);
	invalidate();
}

void ModeWindow::close()
{
	setVisible(false);
	setTouchable(false);
	invalidate();
}
void ModeWindow::PosBotonModalPressed()
{
	close();
	if(posCb && posCb->isValid())
	{
		posCb->execute();
	}
}
void ModeWindow::IdleBotonModalPressed()
{
    close();
    if (idleCb && idleCb->isValid())
    {
        idleCb->execute();
    }
}
