
#!/usr/bin/env bash

# 1. Create File
createFile() {
    local filename="$1"
    local content="$2"

    if ! printf "%s" "$content" > "$filename"; then
        echo "Error creating file: $filename" >&2
        return 1
    fi

    echo "File '$filename' created successfully."
}

# 2. Delete File
deleteFile() {
    local filename="$1"

    if rm -- "$filename"; then
        echo "File '$filename' deleted successfully."
    else
        echo "Error deleting file: $filename" >&2
        return 1
    fi
}

# 3. Copy File
copyFile() {
    local src="$1"
    local dest="$2"

    if cp -- "$src" "$dest"; then
        echo "File copied from '$src' to '$dest' successfully."
    else
        echo "Error copying file: $src to $dest" >&2
        return 1
    fi
}

# 4. Move File
moveFile() {
    local src="$1"
    local dest="$2"

    if mv -- "$src" "$dest"; then
        echo "File moved from '$src' to '$dest' successfully."
    else
        echo "Error moving file: $src to $dest" >&2
        return 1
    fi
}

# Main function
main() {
    local file1="test_file.txt"
    local file2="copied_file.txt"
    local file3="moved_file.txt"

    echo "--- 1. Creating File ---"
    createFile "$file1" "Hello! bash makes file management simple.
"

    echo
    echo "--- 2. Copying File ---"
    copyFile "$file1" "$file2"

    echo
    echo "--- 3. Moving File ---"
    moveFile "$file2" "$file3"

    echo
    echo "--- 4. Deleting Files ---"
    deleteFile "$file1"
    deleteFile "$file3"
}

main
