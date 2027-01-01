<?php
// Licznik odwiedzin strony DipStick PL, SQ7ACP.
// Zapisuje same liczby (bez adresow IP i ciasteczek) w pliku licznik_dane.json obok.
// POST dolicza odwiedziny, GET tylko pokazuje stan.
date_default_timezone_set('Europe/Warsaw');
header('Content-Type: application/json; charset=utf-8');
header('Cache-Control: no-store, max-age=0');

$f = @fopen(__DIR__ . '/licznik_dane.json', 'c+');
if (!$f || !flock($f, LOCK_EX)) { http_response_code(500); exit('{"blad":"brak dostepu do pliku"}'); }
$t = stream_get_contents($f);
$d = json_decode($t, true);
// Uszkodzonego pliku nie zerujemy, zeby nie stracic licznika
if (trim($t) !== '' && (!is_array($d) || !isset($d['razem'], $d['dzien'], $d['dzis']))) { http_response_code(500); exit('{"blad":"uszkodzony plik danych"}'); }
if (!is_array($d)) $d = array('razem' => 0, 'dzien' => '', 'dzis' => 0);
if ($d['dzien'] !== date('Y-m-d')) { $d['dzien'] = date('Y-m-d'); $d['dzis'] = 0; }
if ($_SERVER['REQUEST_METHOD'] === 'POST') {
  $d['razem']++; $d['dzis']++;
  rewind($f); ftruncate($f, 0); fwrite($f, json_encode($d)); fflush($f);
}
flock($f, LOCK_UN);
fclose($f);
echo json_encode(array('razem' => (int)$d['razem'], 'dzis' => (int)$d['dzis']));
