-- init.sql - database schema for the Student Information System
-- Executed automatically by the postgres image on the FIRST start
-- (only when the data volume is empty).

CREATE TABLE IF NOT EXISTS students (
    id          INTEGER      PRIMARY KEY CHECK (id > 0),
    name        VARCHAR(50)  NOT NULL,
    surname     VARCHAR(50)  NOT NULL,
    department  VARCHAR(50)  NOT NULL,
    email       VARCHAR(100) NOT NULL UNIQUE,
    created_at  TIMESTAMPTZ  NOT NULL DEFAULT now(),
    updated_at  TIMESTAMPTZ  NOT NULL DEFAULT now()
);
