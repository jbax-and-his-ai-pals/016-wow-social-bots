"""Provision only the project-local MySQL instance started with .local/runtime/mysql.ini."""

import json
from pathlib import Path
import secrets
import subprocess


def main() -> None:
    project = Path(__file__).resolve().parent.parent
    runtime = project / ".local/runtime"
    mysql = Path(r"C:\Users\baxte\Downloads\DrePack\mysql\bin\mysql.exe")
    root_options = runtime / "mysql-root-client.ini"
    command = [str(mysql)]
    command += [f"--defaults-file={root_options}"] if root_options.exists() else ["--no-defaults"]
    command += ["--protocol=tcp", "--host=127.0.0.1", "--port=3307", "--user=root", "--batch", "--skip-column-names"]

    result = subprocess.run(command, input="SELECT @@datadir;", capture_output=True, text=True, check=True)
    actual_data = Path(result.stdout.strip()).resolve()
    if actual_data != (runtime / "mysql-data").resolve():
        raise RuntimeError("Refusing to provision a MySQL instance outside this project's test data directory")

    credentials = json.loads((runtime / "database-secret.json").read_text(encoding="utf-8"))
    # Generated values contain only safe alphanumerics, but reject edits rather than interpolating arbitrary SQL.
    if credentials["user"] != "ambient" or not all(c in "0123456789abcdef" for c in credentials["password"]):
        raise RuntimeError("Unexpected test database credentials")
    statements = [f"CREATE USER IF NOT EXISTS 'ambient'@'127.0.0.1' IDENTIFIED BY '{credentials['password']}';"]
    for database in ("ambient_auth", "ambient_world", "ambient_characters", "ambient_playerbots"):
        statements += [
            f"CREATE DATABASE IF NOT EXISTS `{database}` CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;",
            f"GRANT ALL PRIVILEGES ON `{database}`.* TO 'ambient'@'127.0.0.1';",
        ]
    if not root_options.exists():
        root_password = secrets.token_hex(24)
        statements.append(f"ALTER USER 'root'@'localhost' IDENTIFIED BY '{root_password}';")
        # Write before applying so a successful password change is recoverable if interrupted.
        root_options.write_text(f"[client]\npassword={root_password}\n", encoding="utf-8", newline="\n")
    subprocess.run(command, input="\n".join(statements), capture_output=True, text=True, check=True)
    print("Provisioned four ambient_* schemas on the verified project-local MySQL instance.")
    print("The test DB account is limited to those schemas. Generated credentials stay under ignored .local/.")


if __name__ == "__main__":
    main()
