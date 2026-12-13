"""Generate isolated runtime configuration. Does not start services or alter DrePack."""

import argparse
import json
from pathlib import Path
import re
import secrets


def write_config(template: Path, destination: Path, settings: dict[str, str]) -> None:
    text = template.read_text(encoding="utf-8-sig")
    for key, value in settings.items():
        pattern = rf"(?m)^{re.escape(key)}\s*=.*$"
        text, count = re.subn(pattern, lambda _: f"{key} = {value}", text)
        if count != 1:
            raise RuntimeError(f"Expected one active setting for {key}, found {count}")
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_text(text, encoding="utf-8", newline="\n")


def quoted(path: Path) -> str:
    return f'"{path.as_posix()}"'


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repack", type=Path, default=Path(r"C:\Users\baxte\Downloads\DrePack"))
    args = parser.parse_args()
    project = Path(__file__).resolve().parent.parent
    core = project / ".local/azerothcore-wotlk"
    runtime = project / ".local/runtime"
    mysql_root = args.repack / "mysql"
    for path in (runtime, runtime / "logs", runtime / "mysql-data", runtime / "mysql-tmp"):
        path.mkdir(parents=True, exist_ok=True)

    # Random credentials are only for the separate test database instance.
    # Persist them privately under the ignored .local directory, never in authored docs.
    credential_file = runtime / "database-secret.json"
    if credential_file.exists():
        credentials = json.loads(credential_file.read_text(encoding="utf-8"))
    else:
        credentials = {"user": "ambient", "password": secrets.token_hex(24)}
        credential_file.write_text(json.dumps(credentials), encoding="utf-8")
    connection = f"127.0.0.1;3307;{credentials['user']};{credentials['password']};"
    shared = {
        "BindIP": '"127.0.0.1"',
        "LogsDir": quoted(runtime / "logs"),
        "SourceDirectory": quoted(core),
        "MySQLExecutable": quoted(mysql_root / "bin/mysql.exe"),
        "LoginDatabaseInfo": f'"{connection}ambient_auth"',
    }
    write_config(core / "src/server/apps/authserver/authserver.conf.dist", runtime / "configs/authserver.conf", {
        **shared,
        "RealmServerPort": "3725",
    })
    write_config(core / "src/server/apps/worldserver/worldserver.conf.dist", runtime / "configs/worldserver.conf", {
        **shared,
        "WorldServerPort": "8086",
        "WorldDatabaseInfo": f'"{connection}ambient_world"',
        "CharacterDatabaseInfo": f'"{connection}ambient_characters"',
        "DataDir": quoted(args.repack / "data"),
        "Ra.Enable": "0",
        "SOAP.Enabled": "0",
        "Console.Enable": "1",
    })
    write_config(core / "modules/mod-playerbots/conf/playerbots.conf.dist", runtime / "configs/modules/playerbots.conf", {
        "PlayerbotsDatabaseInfo": f'"{connection}ambient_playerbots"',
        "Playerbots.Enabled": "1",
        "Playerbots.RandomBotAutologin": "1",
        "Playerbots.MinRandomBots": "2",
        "Playerbots.MaxRandomBots": "2",
        "Playerbots.RandomBotAccountCount": "1",
        "Playerbots.AddClassAccountPoolSize": "0",
    })
    mysql_config = f"""[mysqld]
basedir={mysql_root.as_posix()}
datadir={(runtime / 'mysql-data').as_posix()}
tmpdir={(runtime / 'mysql-tmp').as_posix()}
port=3307
bind-address=127.0.0.1
mysqlx=OFF
innodb-buffer-pool-size=128M
performance-schema=OFF
pid-file={(runtime / 'mysql.pid').as_posix()}
log-error={(runtime / 'logs/mysql.log').as_posix()}
"""
    (runtime / "mysql.ini").write_text(mysql_config, encoding="utf-8", newline="\n")
    print(f"Prepared isolated configuration in {runtime}")
    print("Test ports: MySQL 3307, auth 3725, world 8086. This command does not start services.")


if __name__ == "__main__":
    main()
