<?php
// 1. Get text input
$name = $_POST['name'] ?? '';

// 2. Get checkbox (checked = 1, unchecked = 0)
$bin = isset($_POST['bin']) ? 1 : 0;

// 3. Handle file upload
if (isset($_FILES['myfile']) && $_FILES['myfile']['error'] === UPLOAD_ERR_OK) {
    $tmpName = $_FILES['myfile']['tmp_name'];
    $fileName = basename($_FILES['myfile']['name']);
    $fileSize = $_FILES['myfile']['size'];
    $fileType = $_FILES['myfile']['type'];

    // Destination folder (must exist and be writable)
    $uploadDir = "uploads/";
    $destination = $uploadDir . $fileName;

    if (move_uploaded_file($tmpName, $destination)) {
        echo "File uploaded successfully.<br>";
    } else {
        echo "Failed to upload file.<br>";
    }
} else {
    echo "No file uploaded or error occurred.<br>";
}

// Output received data
echo "Name: " . htmlspecialchars($name) . "<br>";
echo "Bin: " . ($bin ? "Checked" : "Not checked") . "<br>";
?>