echo "Select file format:"
echo "1. Text file (.txt)"
echo "2. Word file (.docx)"

echo "Enter your choice:"

read choice

echo "Enter filename:"

read filename
if [ $choice -eq 1 ];then

    if [ -e $filename.txt ];then
        echo "Existing file found: $filename.txt"
        echo "Deleting existing file..."
        rm $filename.txt
        
    else
        echo "File '$filename.txt' does not exist."
    fi
touch $filename.txt
echo "New empty file '$filename.txt' created successfully!"

else
    if [ -e $filename.docx ];then
        echo "Existing file found: $filename.docx"
        echo "Deleting existing file..."
        rm $filename.docx
    else
        echo "File '$filename.docx' does not exist."
    fi
touch $filename.docx
echo "New empty file '$filename.docx' created successfully!"

fi

