<?php
  $servername = "localhost";

  // ERSETZEN mit deinem Datenbanknamen
  $dbname = "dbname";
  // ERSETZEN mit Datenbank-Benutzer
  $username = "dbuser";
  // ERSETZEN mit Datenbank-Benutzerpasswort
  $password = "dbpassword";

  function insertReading($sensor, $location, $value1, $value2, $value3) {
    global $servername, $username, $password, $dbname;

    // Verbindung erstellen
    $conn = new mysqli($servername, $username, $password, $dbname);
    // Verbindung prüfen
    if ($conn->connect_error) {
      die("Verbindung fehlgeschlagen: " . $conn->connect_error);
    }

    $sql = "INSERT INTO SensorData (sensor, location, value1, value2, value3)
    VALUES ('" . $sensor . "', '" . $location . "', '" . $value1 . "', '" . $value2 . "', '" . $value3 . "')";

    if ($conn->query($sql) === TRUE) {
      return "Neuer Datensatz erfolgreich erstellt";
    }
    else {
      return "Fehler: " . $sql . "<br>" . $conn->error;
    }
    $conn->close();
  }
  
  function getAllReadings($limit) {
    global $servername, $username, $password, $dbname;

    // Verbindung erstellen
    $conn = new mysqli($servername, $username, $password, $dbname);
    // Verbindung prüfen
    if ($conn->connect_error) {
      die("Verbindung fehlgeschlagen: " . $conn->connect_error);
    }

    $sql = "SELECT id, sensor, location, value1, value2, value3, reading_time FROM SensorData order by reading_time desc limit " . $limit;
    if ($result = $conn->query($sql)) {
      return $result;
    }
    else {
      return false;
    }
    $conn->close();
  }
  function getLastReadings() {
    global $servername, $username, $password, $dbname;

    // Verbindung erstellen
    $conn = new mysqli($servername, $username, $password, $dbname);
    // Verbindung prüfen
    if ($conn->connect_error) {
      die("Verbindung fehlgeschlagen: " . $conn->connect_error);
    }

    $sql = "SELECT id, sensor, location, value1, value2, value3, reading_time FROM SensorData order by reading_time desc limit 1" ;
    if ($result = $conn->query($sql)) {
      return $result->fetch_assoc();
    }
    else {
      return false;
    }
    $conn->close();
  }

  function minReading($limit, $value) {
     global $servername, $username, $password, $dbname;

    // Verbindung erstellen
    $conn = new mysqli($servername, $username, $password, $dbname);
    // Verbindung prüfen
    if ($conn->connect_error) {
      die("Verbindung fehlgeschlagen: " . $conn->connect_error);
    }

    $sql = "SELECT MIN(" . $value . ") AS min_amount FROM (SELECT " . $value . " FROM SensorData order by reading_time desc limit " . $limit . ") AS min";
    if ($result = $conn->query($sql)) {
      return $result->fetch_assoc();
    }
    else {
      return false;
    }
    $conn->close();
  }

  function maxReading($limit, $value) {
     global $servername, $username, $password, $dbname;

    // Verbindung erstellen
    $conn = new mysqli($servername, $username, $password, $dbname);
    // Verbindung prüfen
    if ($conn->connect_error) {
      die("Verbindung fehlgeschlagen: " . $conn->connect_error);
    }

    $sql = "SELECT MAX(" . $value . ") AS max_amount FROM (SELECT " . $value . " FROM SensorData order by reading_time desc limit " . $limit . ") AS max";
    if ($result = $conn->query($sql)) {
      return $result->fetch_assoc();
    }
    else {
      return false;
    }
    $conn->close();
  }

  function avgReading($limit, $value) {
     global $servername, $username, $password, $dbname;

    // Verbindung erstellen
    $conn = new mysqli($servername, $username, $password, $dbname);
    // Verbindung prüfen
    if ($conn->connect_error) {
      die("Verbindung fehlgeschlagen: " . $conn->connect_error);
    }

    $sql = "SELECT AVG(" . $value . ") AS avg_amount FROM (SELECT " . $value . " FROM SensorData order by reading_time desc limit " . $limit . ") AS avg";
    if ($result = $conn->query($sql)) {
      return $result->fetch_assoc();
    }
    else {
      return false;
    }
    $conn->close();
  }
?>
