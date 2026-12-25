//! Radix — an independent desktop calculator (io.github.hakergeniusz.Radix).

mod convert;
mod data;
mod dialogs;
mod entry;
mod fmt;
mod i18n;
mod keypads;
mod popovers;
mod persist;
mod win;

use adw::prelude::*;
use gtk::glib;

const APP_ID: &str = "io.github.hakergeniusz.Radix";

fn main() -> glib::ExitCode {
    if std::env::args().skip(1).any(|a| a == "--version") {
        println!("Radix {}", env!("CARGO_PKG_VERSION"));
        return glib::ExitCode::SUCCESS;
    }
    // Under headless Xvfb the llvmpipe path of the OLD GL renderer drew
    // nothing; NGL fixed it. GTK >= 4.20 renamed NGL to "gl" (and made it
    // the default), so pin the correct name per runtime version (an
    // externally-set GSK_RENDERER still wins). Edition 2024 makes
    // std::env::set_var unsafe, so pin by re-execing with the variable
    // already in the new process's environment — before GTK initializes,
    // with no unsafe code. exec returns only on failure, in which case we
    // fall through and run unpinned.
    if std::env::var_os("GSK_RENDERER").is_none() {
        let renamed =
            gtk::major_version() > 4 || (gtk::major_version() == 4 && gtk::minor_version() >= 20);
        #[cfg(unix)]
        if let Ok(exe) = std::env::current_exe() {
            use std::os::unix::process::CommandExt;
            let mut cmd = std::process::Command::new(exe);
            cmd.args(std::env::args_os().skip(1))
                .env("GSK_RENDERER", if renamed { "gl" } else { "ngl" });
            let _ = cmd.exec();
        }
    }
    let app = adw::Application::builder()
        .application_id(APP_ID)
        .build();
    app.connect_activate(|app| {
        win::RadixWindow::new(app).present();
    });
    app.run()
}
