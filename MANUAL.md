# User Manual

All commands run through the `./sis` wrapper, which starts a short-lived application
container on the private network. Start the environment first with `./scripts/start.sh`.

## Commands

### Add a student
~~~bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
~~~
~~~
Student 1001 added.
~~~
All five options are required.

### List students
~~~bash
./sis list
~~~
~~~
ID      NAME            SURNAME         DEPT        EMAIL
1001    Ali             Yilmaz          CSE         ali@school.edu
1 student(s)
~~~

### Update a student
Only the given fields change; the others keep their values.
~~~bash
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis update --id 1001 --name Mehmet --dept EEE
~~~
~~~
Student 1001 updated.
~~~

### Delete a student
~~~bash
./sis delete --id 1001
~~~
~~~
Student 1001 deleted.
~~~

### Help and version
~~~bash
./sis help
./sis --version
~~~

## Validation rules
| Field | Rule |
|---|---|
| `--id` | Positive integer, unique |
| `--name`, `--surname`, `--dept` | Not empty, at most 50 characters |
| `--email` | Valid format (`user@domain.tld`), at most 100 characters, unique |

Invalid input is rejected before it reaches the database. The database also enforces
`PRIMARY KEY`, `UNIQUE (email)` and `CHECK (id > 0)` as a second line of defence.

## Exit codes
| Code | Meaning | Example |
|---|---|---|
| 0 | Success | Student added |
| 1 | Database error or record not found | Duplicate id/email, unknown id, database unreachable |
| 2 | Invalid command or input | Unknown option, malformed email, missing `--id` |

## Error examples
~~~
$ ./sis add --id 1001 --name X --surname Y --dept Z --email x@school.edu
Error: a student with this id already exists

$ ./sis add --id 5 --name X --surname Y --dept Z --email broken
Error: invalid email address 'broken'

$ ./sis delete --id 9999
Error: student 9999 not found
~~~

## Transactions
Every write (add, update, delete) runs in its own database transaction. It is committed
only when every statement succeeds; on any error the whole transaction is rolled back,
so a failed command never leaves partial changes.

## Logs
Every operation and error is appended with a UTC timestamp to `logs/sis.log`:
~~~
2026-12-15T13:53:55Z [INFO] add id=1001
2026-12-15T13:53:58Z [ERROR] a student with this id already exists
~~~

## Scripts
| Script | Description |
|---|---|
| `./scripts/start.sh` | Create network + volume, start PostgreSQL, wait with `pg_isready`, build and check the app image. Idempotent. |
| `./scripts/stop.sh` | Stop and remove containers and network. Data is kept. |
| `./scripts/reset.sh` | Like `stop.sh`, and also delete the data volume. |
| `./scripts/status.sh` | Show containers, database readiness, network, volume and image. |
| `./scripts/test.sh` | Run all unit and integration tests in a container. |
| `./scripts/push.sh [tag]` | Push the app image (`latest` and an optional version tag) to Docker Hub. |

## Typical demo
~~~bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
~~~
