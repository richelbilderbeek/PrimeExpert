// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <QApplication>
#include <QKeyEvent>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTimer>

#include "primeexpert.h"
#include "primeexpertmenudialog.h"
#include "qtprimeexpertmaindialog.h"
#include "qtprimeexpertmenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_prime_expert()
{
  ribi::PrimeExpert p;
  check(!p.IsPrime(1), "1 is not prime");
  check(p.IsPrime(2), "2 is prime");
  check(p.IsPrime(3), "3 is prime");
  check(!p.IsPrime(4), "4 is not prime");
  check(p.IsPrime(97), "97 is prime");
  check(!p.IsPrime(91), "91 is not prime");
  check(!ribi::PrimeExpert::GetVersion().empty(), "GetVersion");
  check(!ribi::PrimeExpert::GetVersionHistory().empty(), "GetVersionHistory");
  std::stringstream s;
  s << p;
  check(s.str().find("2 3 5 7") == 0, "operator<< shows the known primes");
}

void test_menu_dialog()
{
  ribi::PrimeExpertMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"PrimeExpert", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"PrimeExpert"} ) == 0, "Without arguments, show the help");
  check(d.Execute( {"PrimeExpert", "7", "8"} ) == 0, "Values");
  check(d.Execute( {"PrimeExpert", "seven"} ) == 1, "Invalid value");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(100);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::QtToolPrimeExpertMainDialog d;
  QLineEdit * const edit = d.findChild<QLineEdit*>("edit_value");
  QPlainTextEdit * const text = d.findChild<QPlainTextEdit*>("text");
  const auto shown_for = [edit, text](const QString& value)
  {
    edit->setText(value);
    return text->toPlainText().toStdString();
  };
  check(shown_for("x") == "NaN", "Not a number");
  check(shown_for("1") == "Not prime", "1 is not prime");
  check(shown_for("2") == "Prime", "2 is prime");
  check(shown_for("7").find("Prime") == 0, "7 is prime");
  check(shown_for("8").find("Not prime") == 0, "8 is not prime");
}

void test_qt_menu_dialog()
{
  ribi::QtToolPrimeExpertMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the menu");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the menu");
  d.show();
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_prime_expert();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
